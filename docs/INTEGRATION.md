# BSTEngine 接入说明

## 范围

- **本期**：视频防抖 Stabilize（封装 VideoProcessSDK 1.0.5）
- **预留**：Horizon、SuperNight（仅目录，无实现）

## App 用法

```swift
import BSTEngine

let req = BSTStabilizeRequest(
    videoPath: videoURL.path,
    audioPath: audioURL?.path,
    videoCfgPath: cfgURL.path,
    gyroCfgPath: gyroURL.path,
    outputPath: outURL.path,
    outputSize: .hd1080
)
BSTStabilizeProcessor.shared.process(request: req, progress: { p in
    // 0...100
}, completion: { result in
    // result.status: succeeded / failed / cancelled
})
```

不要 `import VideoProcessSDK`，不要调用 `bstVS*`。

## 平台

厂商二进制仅 **iphoneos arm64**。模拟器可编译；`process` 在模拟器上返回 failed。Podfile `post_install` 会把 BST 相关 framework 从 simulator OTHER_LDFLAGS 中摘掉。
