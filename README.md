# AURELIA AI — Android local-assistant starter

AURELIA AI is an Android/Kotlin starter for a private, on-device assistant. It includes a Jetpack Compose chat UI, first-launch wizard, local Room conversation storage, a GGUF model catalogue/download/import screen, and a JNI bridge that compiles the real `llama.cpp` runtime from source with the Android NDK.

**Important status:** this is a first development foundation, not a finished consumer app. The source includes a real llama.cpp C API integration path, but this repository has not yet been built on Android hardware or validated with the three downloaded models. The GitHub workflow is provided to perform the first native Android build. Do not assume a working APK exists until that workflow completes successfully.

## Technology

- Kotlin + Jetpack Compose for Android UI.
- Room for local chat persistence.
- Android DownloadManager for user-selected model downloads.
- Storage Access Framework (`OpenDocument`) for GGUF import.
- llama.cpp compiled for Android through CMake + NDK; JNI calls load a GGUF file and generate locally.
- GitHub Actions builds the debug APK; no Android Studio is required on your phone.

The native layer uses llama.cpp's documented Android build approach and C API. It currently uses a conservative 2,048-token context and a maximum of 512 generated tokens to reduce memory pressure.

## Project layout

```text
app/src/main/
  java/com/aurelia/ai/
    MainActivity.kt             Compose UI, setup wizard, chat and device-intent actions
    data/ChatStore.kt           Room chat and message persistence
    engine/NativeLlama.kt       JNI bridge declaration
    models/ModelCatalog.kt      Model metadata and device storage helpers
  cpp/
    CMakeLists.txt              Fetches and builds llama.cpp
    native-lib.cpp              llama.cpp JNI inference implementation
  res/mipmap-*/ic_launcher.png  App icon
assets/aurelia-ai-logo.png     Original logo source asset
.github/workflows/build-apk.yml
```

## Models

Model weights are **not included** in the ZIP. They are large and have separate model-card/license terms. Download only models whose license and intended use you have reviewed.

| Mode | Model | File | Approx. download | Suggested RAM floor (rough guidance, not a guarantee) |
|---|---|---|---:|---:|
| Coding | Qwen2.5-Coder-1.5B-Instruct GGUF | Q4_K_M | 1.12 GB | 4 GB |
| Daily | Qwen3-1.7B GGUF | Q8_0 | 1.83 GB | 6 GB |
| Advanced | Qwen3-4B GGUF | Q4_K_M | 2.5 GB | 8 GB |

Actual runtime RAM use exceeds model-file size and depends on context length, Android version, background apps, and device chipset. The suggested RAM floors are conservative rough filters, not compatibility guarantees. Start with the smallest model and close other apps. The 4B model may not be practical on many phones.

Official repositories/model cards:

- Coding: https://huggingface.co/Qwen/Qwen2.5-Coder-1.5B-Instruct-GGUF
- Daily: https://huggingface.co/Qwen/Qwen3-1.7B-GGUF
- Advanced: https://huggingface.co/Qwen/Qwen3-4B-GGUF
- llama.cpp Android documentation: https://github.com/ggml-org/llama.cpp/blob/master/docs/android.md

The Qwen model repositories currently identify Apache-2.0 licensing. Check the exact model card and license file again before redistribution or commercial use. The app downloads from official Hugging Face model repositories; downloaded weights are not bundled or relicensed by this project.

## Build APK using GitHub (no Android Studio)

1. Download and extract this project ZIP on a computer, or use GitHub's web upload from a browser.
2. Create a new repository on GitHub. For example, name it `aurelia-ai`.
3. Upload the **contents** of the extracted `aurelia-ai` folder, preserving folders such as `app`, `.github`, and `assets`. Do not upload the parent folder as an extra nested level.
4. Open the repository's **Actions** tab.
5. Select **Build AURELIA AI APK**. If GitHub asks, enable Actions for the repository.
6. Press **Run workflow** and wait. The first build can take a long time because it downloads and compiles llama.cpp for Android.
7. Open the completed workflow run. Under **Artifacts**, download `aurelia-ai-debug-apk`.
8. Extract the artifact ZIP to get `app-debug.apk`.
9. Transfer the APK to your Android phone and open it. Android may ask you to allow installation from that file manager/browser. Only install APKs you built or otherwise trust.

The workflow builds a **debug APK**, not a Play Store release. It does not sign a production release. Keep the repository public or configure GitHub Actions permissions appropriately if artifact access is blocked.

## Run locally (optional)

You need JDK 17, Android SDK, Android NDK 27.2.12479018, CMake 3.22.1, and Gradle 8.9. Then run:

```bash
gradle :app:assembleDebug
```

The output should be `app/build/outputs/apk/debug/app-debug.apk` if the build succeeds.

## First launch and current device integrations

- First launch shows a setup wizard before chat.
- Email action opens the user's email app with a draft composer; this starter does **not** read inboxes or send messages automatically.
- Calendar action opens Android's event-insertion screen; the user reviews and saves it. Direct calendar querying/editing and reminder management are not implemented yet.
- Browser action opens a user-requested web page. Web access is not part of offline model inference.
- GGUF import uses Android's document picker and copies the chosen model into the app-specific model directory.
- The permission dashboard explains the current integration boundaries. It does not bypass Android permissions.
- No accessibility service, background surveillance, SMS-reading permission, or email OAuth token is requested.

All chat messages are stored in the app's local Room database. Android backup is disabled for the app. Model downloads require internet; local inference itself does not require a server once the model and APK are installed.

## What is implemented vs. not yet verified

Implemented in source:
- Compose setup and chat screens.
- Local Room chat persistence and conversation list.
- Model catalogue, download requests, GGUF import, and model file paths.
- JNI code calling llama.cpp to load a model and generate tokens.
- One-model-at-a-time loading: loading a different model frees the previous context/model.
- Email composer, calendar insert intent, browser intent, and Android settings shortcut.
- GitHub Actions workflow for Android NDK/CMake/Gradle build.

Not yet verified in this delivery:
- Successful GitHub Actions build or APK generation.
- Successful runtime inference on a physical Android phone.
- Model download integrity, actual progress display, and import compatibility across arbitrary GGUF files.
- Memory/RAM compatibility for any particular device.

Not implemented yet:
- Streaming token output and reliable stop-generation control.
- True automatic model routing (mode selection is currently manual).
- Inbox search/read/reply, Gmail OAuth, and message sending.
- Direct calendar read/update/delete APIs and full reminder workflows.
- File browsing/renaming/deleting and document summarization UI.
- Local semantic memory/RAG, encrypted database, model deletion UI, dark/light theme toggle, response regeneration, markdown/code rendering, and full accessibility support.
- Fine-tuning or training pipeline. Models are pretrained; downloading them is not training.

## Privacy and safety

Chat and model data are stored in app-specific device storage. Internet is used for model downloads and user-initiated browser navigation. This starter does not connect to an AI inference server. Email sending, message sending, and destructive file operations are not implemented; future implementations must use explicit user confirmation and Android's supported authorization flows.

## Troubleshooting

- **Native build fails:** check the Actions log for the exact CMake/NDK error. The first compile downloads llama.cpp from its upstream Git repository; network or upstream API changes can break a build.
- **Model does not load:** confirm it is a complete GGUF file supported by the current llama.cpp version, and that the phone has enough free RAM. Try a smaller quantization/model.
- **App says no model installed:** open Models, download or import a GGUF, then select/load it.
- **Download incomplete:** check Android notifications and available storage. Remove a partial file using Android app storage settings before retrying.

## License notes

The AURELIA starter source is provided for personal development. llama.cpp is a separate upstream project with its own license; model weights have their own licenses. Review all upstream licenses before redistribution.
