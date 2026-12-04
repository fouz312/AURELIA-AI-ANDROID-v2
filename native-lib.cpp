#include <jni.h>
#include <algorithm>
#include <string>
#include <vector>
#include <mutex>
#include "llama.h"

namespace {
std::mutex g_mutex;
llama_model* g_model = nullptr;
llama_context* g_context = nullptr;
const llama_vocab* g_vocab = nullptr;
std::string g_loaded_path;

void unload_locked() {
    if (g_context) { llama_free(g_context); g_context = nullptr; }
    if (g_model) { llama_model_free(g_model); g_model = nullptr; }
    g_vocab = nullptr;
    g_loaded_path.clear();
}
}

extern "C" JNIEXPORT jstring JNICALL
Java_com_aurelia_ai_engine_NativeLlama_loadModel(JNIEnv* env, jobject, jstring jpath) {
    const char* chars = env->GetStringUTFChars(jpath, nullptr);
    std::string path(chars ? chars : "");
    if (chars) env->ReleaseStringUTFChars(jpath, chars);
    std::lock_guard<std::mutex> lock(g_mutex);
    if (g_context && g_model && g_loaded_path == path) return env->NewStringUTF("OK");
    unload_locked();
    llama_backend_init();
    auto mp = llama_model_default_params();
    g_model = llama_model_load_from_file(path.c_str(), mp);
    if (!g_model) return env->NewStringUTF("Could not load GGUF model. Check the file and available RAM.");
    auto cp = llama_context_default_params();
    cp.n_ctx = 2048;
    cp.n_batch = 512;
    cp.n_threads = 4;
    cp.n_threads_batch = 4;
    g_context = llama_init_from_model(g_model, cp);
    if (!g_context) { unload_locked(); return env->NewStringUTF("Could not create inference context. This model may exceed device memory."); }
    g_vocab = llama_model_get_vocab(g_model);
    g_loaded_path = path;
    return env->NewStringUTF("OK");
}

extern "C" JNIEXPORT jstring JNICALL
Java_com_aurelia_ai_engine_NativeLlama_generate(JNIEnv* env, jobject, jstring jprompt, jint max_tokens) {
    const char* chars = env->GetStringUTFChars(jprompt, nullptr);
    std::string prompt(chars ? chars : "");
    if (chars) env->ReleaseStringUTFChars(jprompt, chars);
    std::lock_guard<std::mutex> lock(g_mutex);
    if (!g_model || !g_context || !g_vocab) return env->NewStringUTF("ERROR: No model is loaded. Download or import a model first.");

    const int cap = std::max(4096, static_cast<int>(prompt.size() * 2 + 256));
    std::vector<llama_token> tokens(cap);
    int n = llama_tokenize(g_vocab, prompt.c_str(), static_cast<int32_t>(prompt.size()), tokens.data(), static_cast<int32_t>(tokens.size()), true, true);
    if (n < 0) return env->NewStringUTF("ERROR: Prompt is too long for this device.");
    tokens.resize(n);
    llama_memory_clear(llama_get_memory(g_context), true);
    for (size_t offset = 0; offset < tokens.size(); offset += 512) {
        const auto count = static_cast<int32_t>(std::min<size_t>(512, tokens.size() - offset));
        auto prompt_batch = llama_batch_get_one(tokens.data() + offset, count);
        if (llama_decode(g_context, prompt_batch) != 0) return env->NewStringUTF("ERROR: Prompt evaluation failed. Try a shorter conversation.");
    }
    llama_batch batch{};

    auto sparams = llama_sampler_chain_default_params();
    llama_sampler* sampler = llama_sampler_chain_init(sparams);
    llama_sampler_chain_add(sampler, llama_sampler_init_top_k(40));
    llama_sampler_chain_add(sampler, llama_sampler_init_top_p(0.90f, 1));
    llama_sampler_chain_add(sampler, llama_sampler_init_temp(0.7f));
    llama_sampler_chain_add(sampler, llama_sampler_init_dist(LLAMA_DEFAULT_SEED));
    std::string output;
    std::vector<char> piece(8192);
    const int limit = std::max(1, std::min(static_cast<int>(max_tokens), 1024));
    for (int i = 0; i < limit; ++i) {
        llama_token tok = llama_sampler_sample(sampler, g_context, -1);
        if (llama_vocab_is_eog(g_vocab, tok)) break;
        int len = llama_token_to_piece(g_vocab, tok, piece.data(), static_cast<int>(piece.size()), 0, true);
        if (len > 0) output.append(piece.data(), len);
        batch = llama_batch_get_one(&tok, 1);
        if (llama_decode(g_context, batch) != 0) break;
    }
    llama_sampler_free(sampler);
    return env->NewStringUTF(output.c_str());
}

extern "C" JNIEXPORT void JNICALL
Java_com_aurelia_ai_engine_NativeLlama_unload(JNIEnv*, jobject) {
    std::lock_guard<std::mutex> lock(g_mutex);
    unload_locked();
}
