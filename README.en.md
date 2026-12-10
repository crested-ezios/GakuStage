<p align="center">
  <img src="docs/icon.svg" width="84" height="84" alt="GakuStage Icon" />
</p>

<h1 align="center">GakuStage</h1>

<p align="center">
  Standalone 3D Live Stage Host &amp; Control Panel Plugin for <em>Gakuen Idolmaster</em> (PC DMM) (based on GakuLoader)
</p>

<p align="center">
  <a href="https://github.com/54yq/GakuStage/releases"><img src="https://img.shields.io/badge/release-v1.0.14-3b82f6?style=flat-square" alt="Release v1.0.14" /></a>
  <img src="https://img.shields.io/badge/platform-Windows%20x64-64748b?style=flat-square" alt="Windows x64" />
  <img src="https://img.shields.io/badge/host-GakuLoader-8b5cf6?style=flat-square" alt="GakuLoader" />
</p>

<p align="center">
  <a href="README.md">简体中文</a> | <strong>English</strong> | <a href="README.ja.md">日本語</a>
</p>

---

## ✨ What Is This

**GakuStage** lets you **hot-attach built-in 3D Live stages or external custom stages** inside the game's Photography mode, and provides a full stage control panel to fine-tune character performances, preset cameras, stage lighting, mechanical/gimmick VFX, and song audio tracks.

---

## 🎯 Core Features

- **Stage Library (Built-In Stages + External Stages)**
  - Supports category filtering (All-Idol Live / Character Solo / General & Event Stages), keyword search, ready-state filtering, quick jump to the active stage, and on-demand asset ID display.
  - Directly reuses native 3D stage models from the game's local Octo cache to avoid duplicate disk usage.
  - Compatible with standalone external stage bundles (`.bundle` / `.unity3d`), with the `Meni Shuki Rush` external stage sample included.
- **Stage Control Panel**
  - **Master Console & Timeline**: Play/pause, frame-by-frame stepping (previous/next frame), timeline scrubbing, loop playback, bilingual lyrics preview, real-time camera/Live output frame rate monitoring, and one-click collapse/expand via the top handle bar.
  - **Performance & Positioning**: Bind multiple idol slots to photography actors, switch facial expression and lip-sync sources, follow original performance formation or freely fine-tune coordinates (`X`/`Y`/`Z`/yaw), plus scale adaptation, pupil tracking, freeze-on-pause, character props, and sweat curve adjustment.
  - **Camera & Optics**: Switch native Live preset cameras, original song camera height correction, native Live depth of field, camera zoom multiplier, top/bottom letterbox bars, and original background collision isolation.
  - **Lighting & Stage Environment**: Light/shadow conflict handling, 7 quick lighting toggles, and independent control over 8 native stage tracks (lighting, devices & gimmicks, stage VFX, environment & scenery, Gobo projection, physical screens, prop lighting, and Titan overlay).
  - **Audio & Scene BGM Management**: Switch performance audio versions, auto-switch audio on idol selection, independent volume and mute controls; automatically mutes the game's scene BGM when entering Photography mode and restores it on exit (with manual toggle and cross-plugin takeover support).
  - **Advanced · Native Track Inspector**: Built-in dual-pane track search and clip viewer for inspecting and locating native timeline tracks.

---

## 📦 Installation & Usage

### 1. Requirements
- **GakuLoader** installed (along with companion **GakuMotion** / **GakuActors** plugin environment).

### 2. Installing the 1.0 Minimal Package
1. Download `GakuStage-v1.0.14-minimal.zip` from [Releases](https://github.com/54yq/GakuStage/releases).
2. Extract it into the game's `GakuLoader/plugins/` directory with the following structure:
   ```text
   GakuLoader/plugins/
   ├── GakuStage.dll              # Main plugin binary
   ├── GakuStage.UI/              # Frontend control panel
   ├── GakuStage.Assets/          # Stage index & standalone performance asset cache
   ├── GakuMotion.ExternalStage/  # External stage sample bundle (Meni Shuki Rush)
   ├── GakuStage.AudioCache.json  # On-demand audio decoding config
   └── GakuStage.Downloader.json  # Downloader config
   ```
3. Launch the game, enter Photography mode, and open the **GakuStage** panel to use the external stage sample or attach ready built-in stages.

> **About Full Built-In Live Performance Assets**:  
> To keep the base package lightweight, the 1.0 minimal package (~10 MB) does not include offline precompiled performance timeline bundles, performance configs, or cover images.  
> Download them as needed from the companion asset repository **[GakuStage-Assets Releases](https://github.com/54yq/GakuStage-Assets/releases)** (each archive includes the corresponding cover art by default):
> - `GakuStage-v1.0.12-assets-full.7z` (Full song library bundle)
> - `GakuStage-v1.0.12-assets-all-live.7z` (All-Idol Live stage bundle)
> - `GakuStage-v1.0.12-assets-solo-unit.7z` (Character solo & unit stage bundle)
>
> Extract and merge the downloaded archive directly into `GakuLoader/plugins/`.

---

## ⚠️ Known Issues & Upcoming Fixes

The following issues are tracked and will be progressively fixed and optimized in upcoming 1.x releases:

- **"I'm Going to Say It." (《我要说了哦。》) Live Performance**: The latter half of the performance is not yet fully tuned and will be refined and completed later.
- **Lighting Anomalies in Certain Scenes**: A few stage scenes exhibit lighting discrepancies compared to the native Live and will be investigated and corrected one by one.
- **Performance Optimization**: Some complex stages still incur high overhead under high frame rates / multi-track evaluation; frame rate performance will continue to be optimized.

---

## 🛠 Developer Build Guide

This repository contains the full plugin source code, frontend source code, and offline asset processing toolchain:

### 1. Build the C++ Plugin (`GakuStage.dll`)
```powershell
.\build.ps1
```
Build outputs are placed in `build/native/GakuStage.dll` by default.

Use `-ActorsInclude` and `-BridgeInclude` to specify matching interface header directories, and `-PortableVisualStudio` to specify an MSVC installation path. The public GakuBurstBridge headers are sufficient to build external stages and MCP support. Matching Bridge headers containing `GbbEvaluationTrace.h` additionally enable Swing clock, physics takeover, and probe features for GakuStage native performances.

### 2. Build the Frontend Panel (`GakuStage.UI`)
```powershell
node tools/build-panel.mjs
```
Build outputs are placed in `build/panel/GakuStage.UI/` by default.

### 3. Offline Stage Extraction & Verification Tools (`tools/`)
- `tools/prepare_selected_stage.py`: Prepare single-song stage assets and dependencies
- `tools/build_native_live_batch.py`: Batch build built-in Live photography performance bundles
- `tools/extract_stage_covers.py`: Extract stage covers and square song thumbnails from the game's local cache
- `tools/verify_native_live_batch.py`: Batch verify installed stages and performance data

---

## 📚 Technical Documentation

For internal implementation details and verification notes, see the `docs/` directory:
- [Stage Library & Control Panel Design](docs/舞台库与控制台.md)
- [Cache Reuse & Minimal Release Plan](docs/缓存复用与精简发布计划.md)
- [Native Stage Import & Verification](docs/原生舞台导入与验收.md)
- [Photography Performance Presets](docs/摄影演出预设.md)
- [1.x Roadmap & Feature Plan](docs/GakuStage-1.x-后续能力规划方案.md)

---

## 🙏 Acknowledgements

This project would not be possible without the support and inspiration of the following related projects, authors, and open-source tools:

- **GakuLoader Ecosystem** ([@crested-ezios](https://github.com/crested-ezios)): Provides the plugin loading framework, WebView control panel host, and runtime service interfaces.
- **[GakuMotion](https://github.com/crested-ezios/GakuMotion)**: Provides photography actor/clock bridge integration, external stage curve sampling references, and scene BGM muting design (see [`include/GakuMotion-LICENSE.txt`](include/GakuMotion-LICENSE.txt) for license details).
- **[GakuActors](https://github.com/54yq/GakuActors)**: Provides multi-actor photography import, skeleton, and physics integration support.
- **[GakuBurstBridge](https://github.com/crested-ezios/GakuBurstBridge)** & **[GakuAutoTools](https://github.com/crested-ezios/GakuAutoTools)**: Provide low-level bridge headers and automated in-game verification support.
- **UnityPy** & **Vite / React**: Power the offline stage asset parsing toolchain and frontend control panel build, respectively.
