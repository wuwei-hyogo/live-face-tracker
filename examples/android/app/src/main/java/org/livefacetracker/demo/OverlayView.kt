package org.livefacetracker.demo

import android.content.Context
import android.graphics.Canvas
import android.graphics.Color
import android.graphics.Paint
import android.graphics.RectF
import android.util.AttributeSet
import android.view.View
import kotlin.math.min

class OverlayView @JvmOverloads constructor(
    context: Context,
    attrs: AttributeSet? = null
) : View(context, attrs) {
    private val facePaint = Paint(Paint.ANTI_ALIAS_FLAG).apply {
        color = Color.rgb(40, 220, 90)
        style = Paint.Style.STROKE
        strokeWidth = 5f
    }
    private val motionPaint = Paint(Paint.ANTI_ALIAS_FLAG).apply {
        color = Color.rgb(70, 170, 255)
        style = Paint.Style.STROKE
        strokeWidth = 5f
    }

    private var frameWidth = 1
    private var frameHeight = 1
    private var boxes: List<DetectionBox> = emptyList()

    fun update(newBoxes: List<DetectionBox>, width: Int, height: Int) {
        boxes = newBoxes
        frameWidth = width.coerceAtLeast(1)
        frameHeight = height.coerceAtLeast(1)
        postInvalidate()
    }

    override fun onDraw(canvas: Canvas) {
        super.onDraw(canvas)
        val scale = min(width.toFloat() / frameWidth, height.toFloat() / frameHeight)
        val dx = (width - frameWidth * scale) / 2f
        val dy = (height - frameHeight * scale) / 2f

        for (box in boxes) {
            val rect = RectF(
                dx + box.x * scale,
                dy + box.y * scale,
                dx + (box.x + box.width) * scale,
                dy + (box.y + box.height) * scale
            )
            canvas.drawRect(rect, if (box.type == DetectionType.Face) facePaint else motionPaint)
        }
    }
}
