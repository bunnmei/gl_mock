#include <jni.h>

#include "AndroidOut.h"
#include "Renderer.h"

#include <jni.h>
#include <android/native_window_jni.h> // ANativeWindow_fromSurface
#include <android/native_window.h>
#include <EGL/egl.h>
#include <GLES3/gl3.h>

static ANativeWindow* nativeWindow = nullptr;
static EGLDisplay eglDisplay = EGL_NO_DISPLAY;
static EGLSurface eglSurface = EGL_NO_SURFACE;
static EGLContext eglContext = EGL_NO_CONTEXT;
static int width = 0, height = 0;
extern "C" {
JNIEXPORT jlong JNICALL
Java_space_webkombinat_vk_NativeRenderer_nativeInit(JNIEnv* env, jobject thiz, jobject surface) {
    nativeWindow = ANativeWindow_fromSurface(env, surface);

    // EGL初期化
    eglDisplay = eglGetDisplay(EGL_DEFAULT_DISPLAY);
    eglInitialize(eglDisplay, 0, 0);

    EGLConfig config;
    EGLint numConfigs;
    EGLint attribs[] = {
            EGL_RENDERABLE_TYPE, EGL_OPENGL_ES3_BIT,
            EGL_SURFACE_TYPE, EGL_WINDOW_BIT,
            EGL_RED_SIZE, 8, EGL_GREEN_SIZE, 8,
            EGL_BLUE_SIZE, 8, EGL_ALPHA_SIZE, 8,
            EGL_NONE
    };
    eglChooseConfig(eglDisplay, attribs, &config, 1, &numConfigs);

    eglSurface = eglCreateWindowSurface(eglDisplay, config, nativeWindow, nullptr);

    EGLint ctxAttribs[] = { EGL_CONTEXT_CLIENT_VERSION, 3, EGL_NONE };
    eglContext = eglCreateContext(eglDisplay, config, EGL_NO_CONTEXT, ctxAttribs);

    eglMakeCurrent(eglDisplay, eglSurface, eglSurface, eglContext);
    return reinterpret_cast<jlong>(nativeWindow);
}

// サイズ変更
JNIEXPORT void JNICALL
Java_space_webkombinat_vk_NativeRenderer_nativeResize(JNIEnv* env, jobject thiz, jint w, jint h) {
    width = w;
    height = h;
    glViewport(0, 0, width, height);
}

// フレーム描画（Kotlinからループで呼ぶか、Choreographerで呼ぶ）
JNIEXPORT void JNICALL
Java_space_webkombinat_vk_NativeRenderer_nativeRender(JNIEnv* env, jobject thiz) {
    glClearColor(1.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    eglSwapBuffers(eglDisplay, eglSurface);
}

// 破棄
JNIEXPORT void JNICALL
Java_space_webkombinat_vk_NativeRenderer_nativeDestroy(JNIEnv* env, jobject thiz) {
    if (eglDisplay != EGL_NO_DISPLAY) {
        eglMakeCurrent(eglDisplay, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
        if (eglContext != EGL_NO_CONTEXT) eglDestroyContext(eglDisplay, eglContext);
        if (eglSurface != EGL_NO_SURFACE) eglDestroySurface(eglDisplay, eglSurface);
        eglTerminate(eglDisplay);
    }
    if (nativeWindow) {
        ANativeWindow_release(nativeWindow);
        nativeWindow = nullptr;
    }
    eglDisplay = EGL_NO_DISPLAY;
    eglSurface = EGL_NO_SURFACE;
    eglContext = EGL_NO_CONTEXT;
}

}
///*!
// * Handles commands sent to this Android application
// * @param pApp the app the commands are coming from
// * @param cmd the command to handle
// */
//void handle_cmd(android_app *pApp, int32_t cmd) {
//    switch (cmd) {
//        case APP_CMD_INIT_WINDOW:
//            // A new window is created, associate a renderer with it. You may replace this with a
//            // "game" class if that suits your needs. Remember to change all instances of userData
//            // if you change the class here as a reinterpret_cast is dangerous this in the
//            // android_main function and the APP_CMD_TERM_WINDOW handler case.
//            pApp->userData = new Renderer(pApp);
//            break;
//        case APP_CMD_TERM_WINDOW:
//            // The window is being destroyed. Use this to clean up your userData to avoid leaking
//            // resources.
//            //
//            // We have to check if userData is assigned just in case this comes in really quickly
//            if (pApp->userData) {
//                //
//                auto *pRenderer = reinterpret_cast<Renderer *>(pApp->userData);
//                pApp->userData = nullptr;
//                delete pRenderer;
//            }
//            break;
//        default:
//            break;
//    }
//}
//
///*!
// * Enable the motion events you want to handle; not handled events are
// * passed back to OS for further processing. For this example case,
// * only pointer and joystick devices are enabled.
// *
// * @param motionEvent the newly arrived GameActivityMotionEvent.
// * @return true if the event is from a pointer or joystick device,
// *         false for all other input devices.
// */
//bool motion_event_filter_func(const GameActivityMotionEvent *motionEvent) {
//    auto sourceClass = motionEvent->source & AINPUT_SOURCE_CLASS_MASK;
//    return (sourceClass == AINPUT_SOURCE_CLASS_POINTER ||
//            sourceClass == AINPUT_SOURCE_CLASS_JOYSTICK);
//}
//
///*!
// * This the main entry point for a native activity
// */
//void android_main(struct android_app *pApp) {
//    // Can be removed, useful to ensure your code is running
//    aout << "Welcome to android_main" << std::endl;
//
//    // Register an event handler for Android events
//    pApp->onAppCmd = handle_cmd;
//
//    // Set input event filters (set it to NULL if the app wants to process all inputs).
//    // Note that for key inputs, this example uses the default default_key_filter()
//    // implemented in android_native_app_glue.c.
//    android_app_set_motion_event_filter(pApp, motion_event_filter_func);
//
//    // This sets up a typical game/event loop. It will run until the app is destroyed.
//    do {
//        // Process all pending events before running game logic.
//        bool done = false;
//        while (!done) {
//            // 0 is non-blocking.
//            int timeout = 0;
//            int events;
//            android_poll_source *pSource;
//            int result = ALooper_pollOnce(timeout, nullptr, &events,
//                                          reinterpret_cast<void**>(&pSource));
//            switch (result) {
//                case ALOOPER_POLL_TIMEOUT:
//                    [[clang::fallthrough]];
//                case ALOOPER_POLL_WAKE:
//                    // No events occurred before the timeout or explicit wake. Stop checking for events.
//                    done = true;
//                    break;
//                case ALOOPER_EVENT_ERROR:
//                    aout << "ALooper_pollOnce returned an error" << std::endl;
//                    break;
//                case ALOOPER_POLL_CALLBACK:
//                    break;
//                default:
//                    if (pSource) {
//                        pSource->process(pApp, pSource);
//                    }
//            }
//        }
//
//        // Check if any user data is associated. This is assigned in handle_cmd
//        if (pApp->userData) {
//            // We know that our user data is a Renderer, so reinterpret cast it. If you change your
//            // user data remember to change it here
//            auto *pRenderer = reinterpret_cast<Renderer *>(pApp->userData);
//
//            // Process game input
//            pRenderer->handleInput();
//
//            // Render a frame
//            pRenderer->render();
//        }
//    } while (!pApp->destroyRequested);
//}
//}