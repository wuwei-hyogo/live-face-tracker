package org.livefacetracker.demo

import android.Manifest
import android.app.Activity
import android.content.Context
import android.content.pm.PackageManager
import android.graphics.ImageFormat
import android.hardware.camera2.CameraCaptureSession
import android.hardware.camera2.CameraDevice
import android.hardware.camera2.CameraManager
import android.media.Image
import android.media.ImageReader
import android.os.Bundle
import android.os.Handler
import android.os.HandlerThread
import android.view.Surface
import android.view.TextureView
import android.widget.FrameLayout
import android.widget.TextView
import java.io.File
import java.nio.ByteBuffer

class MainActivity : Activity() {
    private lateinit var textureView: TextureView
    private lateinit var overlayView: OverlayView
    private lateinit var statusView: TextView
    private lateinit var tracker: TrackerNative

    private var cameraDevice: CameraDevice? = null
    private var imageReader: ImageReader? = null
    private val cameraThread = HandlerThread("camera").apply { start() }
    private val cameraHandler = Handler(cameraThread.looper)

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        tracker = TrackerNative()

        textureView = TextureView(this)
        overlayView = OverlayView(this)
        statusView = TextView(this).apply {
            setTextColor(0xffffffff.toInt())
            textSize = 14f
            setPadding(24, 24, 24, 24)
            text = "Loading cascade..."
        }

        setContentView(FrameLayout(this).apply {
            addView(textureView, FrameLayout.LayoutParams(-1, -1))
            addView(overlayView, FrameLayout.LayoutParams(-1, -1))
            addView(statusView, FrameLayout.LayoutParams(-2, -2))
        })

        val cascade = copyCascadeAsset()
        if (cascade != null && tracker.loadCascade(cascade.absolutePath)) {
            statusView.text = "Ready"
        } else {
            statusView.text = "Missing haarcascade_frontalface_default.xml in assets"
        }

        if (checkSelfPermission(Manifest.permission.CAMERA) == PackageManager.PERMISSION_GRANTED) {
            openCamera()
        } else {
            requestPermissions(arrayOf(Manifest.permission.CAMERA), 10)
        }
    }

    override fun onRequestPermissionsResult(requestCode: Int, permissions: Array<out String>, results: IntArray) {
        super.onRequestPermissionsResult(requestCode, permissions, results)
        if (requestCode == 10 && results.firstOrNull() == PackageManager.PERMISSION_GRANTED) {
            openCamera()
        }
    }

    private fun openCamera() {
        val manager = getSystemService(Context.CAMERA_SERVICE) as CameraManager
        val cameraId = manager.cameraIdList.firstOrNull() ?: return
        if (checkSelfPermission(Manifest.permission.CAMERA) != PackageManager.PERMISSION_GRANTED) return

        manager.openCamera(cameraId, object : CameraDevice.StateCallback() {
            override fun onOpened(camera: CameraDevice) {
                cameraDevice = camera
                startPreview(camera)
            }

            override fun onDisconnected(camera: CameraDevice) = camera.close()
            override fun onError(camera: CameraDevice, error: Int) = camera.close()
        }, cameraHandler)
    }

    private fun startPreview(camera: CameraDevice) {
        val surfaceTexture = textureView.surfaceTexture ?: return
        surfaceTexture.setDefaultBufferSize(640, 480)
        val previewSurface = Surface(surfaceTexture)

        imageReader = ImageReader.newInstance(640, 480, ImageFormat.YUV_420_888, 2).apply {
            setOnImageAvailableListener({ reader ->
                reader.acquireLatestImage()?.use { image ->
                    val nv21 = image.toNv21()
                    val boxes = tracker.detect(nv21, image.width, image.height)
                    overlayView.update(boxes, image.width, image.height)
                    statusView.post { statusView.text = "faces/motion: ${boxes.size}" }
                }
            }, cameraHandler)
        }

        val targets = listOf(previewSurface, imageReader!!.surface)
        camera.createCaptureSession(targets, object : CameraCaptureSession.StateCallback() {
            override fun onConfigured(session: CameraCaptureSession) {
                val request = camera.createCaptureRequest(CameraDevice.TEMPLATE_PREVIEW).apply {
                    addTarget(previewSurface)
                    addTarget(imageReader!!.surface)
                }.build()
                session.setRepeatingRequest(request, null, cameraHandler)
            }

            override fun onConfigureFailed(session: CameraCaptureSession) {
                statusView.text = "Camera configuration failed"
            }
        }, cameraHandler)
    }

    private fun copyCascadeAsset(): File? {
        val output = File(filesDir, "haarcascade_frontalface_default.xml")
        return try {
            assets.open("haarcascade_frontalface_default.xml").use { input ->
                output.outputStream().use { input.copyTo(it) }
            }
            output
        } catch (_: Exception) {
            null
        }
    }

    override fun onDestroy() {
        cameraDevice?.close()
        imageReader?.close()
        tracker.close()
        cameraThread.quitSafely()
        super.onDestroy()
    }
}

private fun Image.toNv21(): ByteArray {
    val y = planes[0].buffer.toByteArray()
    val u = planes[1].buffer.toByteArray()
    val v = planes[2].buffer.toByteArray()
    val output = ByteArray(width * height * 3 / 2)
    System.arraycopy(y, 0, output, 0, y.size.coerceAtMost(width * height))

    var offset = width * height
    val chromaSize = minOf(u.size, v.size)
    for (i in 0 until chromaSize) {
        if (offset + 1 >= output.size) break
        output[offset++] = v[i]
        output[offset++] = u[i]
    }
    return output
}

private fun ByteBuffer.toByteArray(): ByteArray {
    val copy = ByteArray(remaining())
    get(copy)
    return copy
}
