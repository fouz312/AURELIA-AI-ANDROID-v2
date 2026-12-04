# AURELIA AI roadmap

## Phase 1 — build and validate native inference
- Run the included GitHub Actions build.
- Fix any NDK/CMake/API drift found by the compiler.
- Install debug APK on an arm64 Android device.
- Test one small GGUF model, then test model switching and memory pressure.
- Add checksum validation and persistent download progress.

## Phase 2 — complete model management
- Detect partial downloads and resume/retry safely.
- Add explicit delete-model confirmation and storage accounting.
- Read GGUF metadata before allowing a model to be selected.
- Detect low-memory conditions and lower context size dynamically.
- Add a true unload button and unload on app background when safe.

## Phase 3 — agent integrations
- Gmail: OAuth using the provider's supported flow; read/search only after explicit authorization; sending requires a confirmation screen.
- Calendar: Android Calendar Provider with runtime permission only when the user enables it; all create/update/delete operations reviewed before commit.
- Files: SAF document/tree picker; operate only on granted URIs; confirm overwrites and deletions.
- Messaging: use Android Sharesheet or explicit intents; do not read other apps' private message stores.
- Browser: use ACTION_VIEW or an explicitly user-selected page; do not transmit private conversation data without consent.

## Phase 4 — local memory and UX
- Add user-controlled memory records with view/edit/delete controls.
- Add optional local RAG over user-selected documents.
- Add streaming tokens, cancellation, markdown/code rendering, copy, regenerate, and search.
- Add settings for theme, context length, CPU threads, and model preferences.

## Training terminology
- The selected Qwen models are pretrained weights.
- Downloading a pretrained model is not training.
- System prompts configure behavior but do not change model weights.
- RAG retrieves local user-approved content at inference time; it is not fine-tuning.
- If fine-tuning is later desired, run it on suitable external hardware with a curated, license-reviewed dataset and export a compatible model. The phone remains an inference device.
