<p align="center">
  <img src="docs/icon.svg" width="84" height="84" alt="GakuStage Icon" />
</p>

<h1 align="center">GakuStage</h1>

<p align="center">
  『学園アイドルマスター』（PC DMM版）向け独立 3D ライブステージホスト＆コントロールパネルプラグイン（GakuLoader ベース）
</p>

<p align="center">
  <a href="https://github.com/54yq/GakuStage/releases"><img src="https://img.shields.io/badge/release-v1.0.14-3b82f6?style=flat-square" alt="Release v1.0.14" /></a>
  <img src="https://img.shields.io/badge/platform-Windows%20x64-64748b?style=flat-square" alt="Windows x64" />
  <img src="https://img.shields.io/badge/host-GakuLoader-8b5cf6?style=flat-square" alt="GakuLoader" />
</p>

<p align="center">
  <a href="README.md">简体中文</a> | <a href="README.en.md">English</a> | <strong>日本語</strong>
</p>

---

## ✨ 概要

**GakuStage** は、ゲームの撮影モード内で**ゲーム内蔵の 3D ライブステージや外部カスタムステージをホットアタッチ**できるプラグインです。キャラクターの演出、プリセットカメラ、ステージ照明、ギミックエフェクト、楽曲音源を細かく調整できる充実したステージコントロールパネルを提供します。

---

## 🎯 主な機能

- **ステージライブラリ（内蔵ステージ＋外部ステージ）**
  - カテゴリ絞り込み（全体ライブ／ソロ曲／汎用・イベントステージ）、キーワード検索、準備完了フィルター、現在のステージへのクイック移動、必要に応じたアセット ID 表示に対応します。
  - ゲームのローカル Octo キャッシュにあるネイティブ 3D ステージモデルを直接再利用し、ディスク容量の重複消費を抑えます。
  - 外部の独立ステージバンドル（`.bundle` / `.unity3d`）に対応し、`Meni Shuki Rush` 外部ステージサンプルを同梱しています。
- **ステージコントロールパネル**
  - **メインコンソール＆タイムライン**：再生／一時停止、1 フレーム単位のステップ移動（前フレーム／次フレーム）、シークバー操作、ループ再生、バイリンガル歌詞プレビュー、カメラ／ライブ出力のリアルタイムフレームレート監視、および上部ハンドルバーによるワンクリック格納・展開に対応します。
  - **演出と配置**：複数アイドル枠への撮影キャラクター割り当て、表情・リップシンクソースの切り替え、元の演出立ち位置への追従または自由な座標微調整（X/Y/Z/向き）、さらに体型比率補正、瞳追従、一時停止時のポーズ固定、小道具、汗カーブの微調整が可能です。
  - **カメラと光学設定**：元ライブのプリセットカメラ切り替え、原曲カメラ高さ補正、元ライブの被写界深度（DoF）、カメラ倍率、上下黒帯（レターボックス）、元背景のコリジョン隔離に対応します。
  - **照明とステージ環境**：光影競合処理、7 系統の照明クイックトグル、および 8 本のネイティブステージトラック（照明、装置・ギミック、ステージ VFX、環境・背景、ゴボ投影、実体スクリーン、小道具ライト、Titan オーバーレイ）の個別制御が可能です。
  - **オーディオ＆シーン BGM 管理**：演出音源バージョンの切り替え、アイドル選択時の自動音源切り替え、個別音量とミュートに対応します。撮影モード開始時にゲームのシーン BGM を自動ミュートし、終了時に自動復元します（手動切り替えおよびプラグイン間の引き継ぎにも対応）。
  - **高度機能 · ネイティブトラックインスペクター**：ネイティブタイムライントラックの調査や特定に便利な 2 ペイン構成のトラック検索・クリップビューアを内蔵しています。

---

## 📦 インストールと使い方

### 1. 動作要件
- **GakuLoader**（および連携する **GakuMotion** / **GakuActors** プラグイン環境）が導入済みであること。

### 2. 1.0 ミニマルパッケージの導入
1. [Releases](https://github.com/54yq/GakuStage/releases) から `GakuStage-v1.0.14-minimal.zip` をダウンロードします。
2. ゲームの `GakuLoader/plugins/` ディレクトリに展開し、以下の構成にします：
   ```text
   GakuLoader/plugins/
   ├── GakuStage.dll              # プラグイン本体
   ├── GakuStage.UI/              # フロントエンドコントロールパネル
   ├── GakuStage.Assets/          # ステージインデックス＆独立演出アセットキャッシュ
   ├── GakuMotion.ExternalStage/  # 外部ステージサンプル（Meni Shuki Rush）
   ├── GakuStage.AudioCache.json  # オンデマンド音声デコード設定
   └── GakuStage.Downloader.json  # ダウンローダー設定
   ```
3. ゲームを起動して撮影モードに入り、**GakuStage** パネルを開くと、外部ステージサンプルや準備済みの内蔵ステージを利用できます。

> **内蔵ライブ完全演出リソースについて**：  
> 基本パッケージの肥大化を防ぐため、1.0 ミニマルパッケージ（約 10 MB）にはオフライン事前コンパイル済みの演出タイムラインバンドル、演出設定、ジャケット画像は含まれていません。  
> 必要に応じて別リポジトリ **[GakuStage-Assets Releases](https://github.com/54yq/GakuStage-Assets/releases)** からダウンロードしてください（各パッケージには対応するジャケット画像が標準で含まれます）：
> - `GakuStage-v1.0.12-assets-full.7z`（全楽曲パック）
> - `GakuStage-v1.0.12-assets-all-live.7z`（全体ライブステージパック）
> - `GakuStage-v1.0.12-assets-solo-unit.7z`（ソロ・ユニット曲ステージパック）
>
> ダウンロード後、`GakuLoader/plugins/` ディレクトリへそのまま上書き展開してください。

---

## ⚠️ 既知の問題と今後の修正予定

以下の問題は記録済みであり、今後の 1.x バージョンで順次修正・最適化を予定しています：

- **《我要说了哦。》ライブ演出**：後半の演出がまだ十分に調整されておらず、今後さらにブラッシュアップして補完予定です。
- **一部シーンでの照明異常**：一部のステージシーンで元ライブと照明表現が異なる問題があり、順次調査・修正します。
- **パフォーマンス最適化**：一部の複雑なステージでは高フレームレート／マルチトラック評価時の負荷が高いため、フレームレート性能を継続的に最適化します。

---

## 🛠 開発者向けビルドガイド

本リポジトリにはプラグイン本体ソースコード、フロントエンドソースコード、およびオフラインアセット処理ツールチェーンが一式含まれています：

### 1. C++ プラグインのビルド（`GakuStage.dll`）
```powershell
.\build.ps1
```
ビルド成果物はデフォルトで `build/native/GakuStage.dll` に出力されます。

`-ActorsInclude` および `-BridgeInclude` で対応するインターフェースヘッダディレクトリを指定し、`-PortableVisualStudio` で MSVC のインストールパスを指定できます。公開版の GakuBurstBridge ヘッダのみで外部ステージおよび MCP 機能のビルドが可能です。`GbbEvaluationTrace.h` を含む対応 Bridge ヘッダを使用すると、GakuStage ネイティブ演出の Swing クロック、物理乗っ取り、プローブ機能が追加で有効になります。

### 2. フロントエンドパネルのビルド（`GakuStage.UI`）
```powershell
node tools/build-panel.mjs
```
ビルド成果物はデフォルトで `build/panel/GakuStage.UI/` に出力されます。

### 3. オフラインステージ抽出・検証ツール（`tools/`）
- `tools/prepare_selected_stage.py`：単曲ステージアセットおよび依存関係の準備
- `tools/build_native_live_batch.py`：内蔵ライブ撮影演出パックの一括ビルド
- `tools/extract_stage_covers.py`：ゲームローカルキャッシュからのステージカバー・楽曲スクエア画像抽出
- `tools/verify_native_live_batch.py`：インストール済みステージおよび演出データの一括検証

---

## 📚 技術ドキュメント

内部実装や検証記録の詳細は `docs/` ディレクトリを参照してください：
- [ステージライブラリとコントロールパネル設計書](docs/舞台库与控制台.md)
- [キャッシュ再利用と軽量配布計画](docs/缓存复用与精简发布计划.md)
- [ネイティブステージのインポートと検証](docs/原生舞台导入与验收.md)
- [撮影演出プリセット説明](docs/摄影演出预设.md)
- [1.x 今後の機能拡張計画](docs/GakuStage-1.x-后续能力规划方案.md)

---

## 🙏 謝辞

本プロジェクトは以下の関連プロジェクト、作者、およびオープンソースツールの支援と着想によって成り立っています：

- **GakuLoader エコシステム**（[@crested-ezios](https://github.com/crested-ezios)）：プラグインローディングフレームワーク、WebView コントロールパネルホスト、ランタイムサービスインターフェースを提供。
- **[GakuMotion](https://github.com/crested-ezios/GakuMotion)**：撮影キャラクター／クロック連携ブリッジ、外部ステージカーブサンプリング参照、シーン BGM ミュート設計を提供（ライセンス詳細は [`include/GakuMotion-LICENSE.txt`](include/GakuMotion-LICENSE.txt) を参照）。
- **[GakuActors](https://github.com/54yq/GakuActors)**：撮影時の複数キャラクターインポート、ボーンおよび物理連携サポートを提供。
- **[GakuBurstBridge](https://github.com/crested-ezios/GakuBurstBridge)** & **[GakuAutoTools](https://github.com/crested-ezios/GakuAutoTools)**：低レイヤーブリッジヘッダおよび実機自動検証サポートを提供。
- **UnityPy** & **Vite / React**：オフラインステージアセット解析ツールチェーンとフロントエンドコントロールパネルのビルドを支えています。
