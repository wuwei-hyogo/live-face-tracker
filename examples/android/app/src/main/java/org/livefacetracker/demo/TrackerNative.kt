package org.livefacetracker.demo

class TrackerNative {
    private var handle: Long = create()

    external fun create(): Long
    external fun destroy(handle: Long)
    external fun loadCascade(handle: Long, path: String): Boolean
    external fun detectNv21(
        handle: Long,
        nv21: ByteArray,
        width: Int,
        height: Int,
        scale: Double,
        detectMotion: Boolean
    ): IntArray

    fun loadCascade(path: String): Boolean = loadCascade(handle, path)

    fun detect(nv21: ByteArray, width: Int, height: Int): List<DetectionBox> {
        val raw = detectNv21(handle, nv21, width, height, 0.5, true)
        return raw.asList().chunked(5).mapNotNull {
            if (it.size != 5) return@mapNotNull null
            DetectionBox(
                type = if (it[0] == 0) DetectionType.Face else DetectionType.Motion,
                x = it[1],
                y = it[2],
                width = it[3],
                height = it[4]
            )
        }
    }

    fun close() {
        if (handle != 0L) {
            destroy(handle)
            handle = 0L
        }
    }

    companion object {
        init {
            System.loadLibrary("live_face_tracker_jni")
        }
    }
}

enum class DetectionType {
    Face,
    Motion
}

data class DetectionBox(
    val type: DetectionType,
    val x: Int,
    val y: Int,
    val width: Int,
    val height: Int
)
