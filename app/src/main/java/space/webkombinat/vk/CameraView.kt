package space.webkombinat.vk

import android.view.Choreographer
import android.view.Surface
import android.view.SurfaceHolder
import android.view.SurfaceView
import androidx.compose.runtime.Composable
import androidx.compose.runtime.getValue
import androidx.compose.runtime.mutableStateOf
import androidx.compose.runtime.remember
import androidx.compose.runtime.setValue
import androidx.compose.ui.Modifier
import androidx.compose.ui.viewinterop.AndroidView

object NativeRenderer {
    init {
        System.loadLibrary("vk")
    }

    external fun nativeInit(surface: Surface): Long
    external fun nativeResize(width: Int, height: Int)
    external fun nativeRender(handle: Long)
    external fun nativeDestroy()
}
@Composable
fun CameraView(modifier: Modifier = Modifier) {

    var nativeHandle by remember { mutableStateOf<Long?>(null) }

    AndroidView(factory = { context ->
        SurfaceView(context).apply {
            holder.addCallback(object : SurfaceHolder.Callback {
                override fun surfaceCreated(holder: SurfaceHolder) {
                    nativeHandle = NativeRenderer.nativeInit(holder.surface)

                    nativeHandle?.let { handle ->
                        Choreographer.getInstance().postFrameCallback(object : Choreographer.FrameCallback {
                            override fun doFrame(frameTimeNanos: Long) {
                                NativeRenderer.nativeRender(handle)
                                Choreographer.getInstance().postFrameCallback(this)
                            }
                        })
                    }
                }
                override fun surfaceChanged(holder: SurfaceHolder, f: Int, w: Int, h: Int) {
                    nativeHandle?.let { NativeRenderer.nativeResize(w, h) }
                }
                override fun surfaceDestroyed(holder: SurfaceHolder) {
                    nativeHandle?.let { NativeRenderer.nativeDestroy() }
                    nativeHandle = null
                }
            })
        }
    })
}
