#include <jni.h>
#include <android/log.h>
#include <GLES2/gl2.h>
#include <GLES2/gl2ext.h>
#include "renderer.h"

#define LOG_TAG "TesteCpp"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

static Renderer* g_renderer = nullptr;

extern "C" {
    
JNIEXPORT void JNICALL
Java_com_example_testecpp_MainActivity_nativeInit(JNIEnv *env, jobject thiz, jint width, jint height) {
    (void)env; (void)thiz; // Suppress unused parameter warnings
    LOGI("Native Init: %d x %d", width, height);
    
    if (g_renderer == nullptr) {
        g_renderer = new Renderer();
    }
    
    g_renderer->init(width, height);
}

JNIEXPORT void JNICALL
Java_com_example_testecpp_MainActivity_nativeRender(JNIEnv *env, jobject thiz) {
    (void)env; (void)thiz; // Suppress unused parameter warnings
    if (g_renderer != nullptr) {
        g_renderer->render();
    }
}

JNIEXPORT void JNICALL
Java_com_example_testecpp_MainActivity_nativePause(JNIEnv *env, jobject thiz) {
    (void)env; (void)thiz; // Suppress unused parameter warnings
    LOGI("Native Pause");
    if (g_renderer != nullptr) {
        g_renderer->pause();
    }
}

JNIEXPORT void JNICALL
Java_com_example_testecpp_MainActivity_nativeResume(JNIEnv *env, jobject thiz) {
    (void)env; (void)thiz; // Suppress unused parameter warnings
    LOGI("Native Resume");
    if (g_renderer != nullptr) {
        g_renderer->resume();
    }
}

JNIEXPORT void JNICALL
Java_com_example_testecpp_MainActivity_nativeDestroy(JNIEnv *env, jobject thiz) {
    (void)env; (void)thiz; // Suppress unused parameter warnings
    LOGI("Native Destroy");
    if (g_renderer != nullptr) {
        g_renderer->destroy();
        delete g_renderer;
        g_renderer = nullptr;
    }
}

JNIEXPORT void JNICALL
Java_com_example_testecpp_MainActivity_nativeTouchEvent(JNIEnv *env, jobject thiz, jint action, jfloat x, jfloat y) {
    (void)env; (void)thiz; // Suppress unused parameter warnings
    if (g_renderer != nullptr) {
        g_renderer->handleTouch(action, x, y);
    }
}

}