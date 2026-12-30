#include <jni.h>
#include <string>
#include <android/log.h>
#include "llama.h"

#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, "ARIS_JNI", __VA_ARGS__)

static llama_model* g_model = nullptr;
static llama_context* g_ctx = nullptr;

extern "C" {

JNIEXPORT jboolean JNICALL
Java_com_arjun_arisos_MainActivity_nativeLoadModel(
        JNIEnv* env, jobject /*thiz*/, jstring modelPath) {
    const char* path = env->GetStringUTFChars(modelPath, nullptr);
    llama_backend_init();

    llama_model_params mparams = llama_model_default_params();
    g_model = llama_model_load_from_file(path, mparams);
    env->ReleaseStringUTFChars(modelPath, path);

    if (!g_model) {
        LOGI("Failed to load model");
        return JNI_FALSE;
    }

    llama_context_params cparams = llama_context_default_params();
    cparams.n_ctx = 2048;
    cparams.n_threads = 4;
    g_ctx = llama_init_from_model(g_model, cparams);
    return (g_ctx != nullptr) ? JNI_TRUE : JNI_FALSE;
}

JNIEXPORT jstring JNICALL
Java_com_arjun_arisos_MainActivity_nativeGenerate(
        JNIEnv* env, jobject /*thiz*/, jstring prompt) {
    if (!g_ctx || !g_model) {
        return env->NewStringUTF("Model not loaded");
    }
    const char* p = env->GetStringUTFChars(prompt, nullptr);
    std::string out = std::string("ARIS local bridge ready for: ") + p;
    env->ReleaseStringUTFChars(prompt, p);
    return env->NewStringUTF(out.c_str());
}

JNIEXPORT void JNICALL
Java_com_arjun_arisos_MainActivity_nativeRelease(JNIEnv*, jobject) {
    if (g_ctx) { llama_free(g_ctx); g_ctx = nullptr; }
    if (g_model) { llama_model_free(g_model); g_model = nullptr; }
    llama_backend_free();
}

}
