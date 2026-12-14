# BSTEngine

C110 视频防抖的 **静态 XCFramework**。包装层是静态库；厂商 `VideoProcessSDK` / `BSTVideoStab` 是仅真机 arm64 的动态库，单独随包分发，不合并进静态归档。

## 环境

- iOS 15.0+
- Swift 5
- Xcode 15+
- CocoaPods，`use_frameworks!` 静态或动态均可

## 安装

```ruby
platform :ios, '15.0'
use_frameworks! :linkage => :static

target 'YourApp' do
  pod 'BSTEngine', :git => 'https://github.com/INMO-X/BSTEngine.git', :tag => '0.1.2'
end
```

厂商库没有模拟器切片。`post_install` 里要给模拟器单独写一条去掉 `VideoProcessSDK` 和 `BSTVideoStab` 的 `OTHER_LDFLAGS`，并且不要保留 `$(inherited)`。Example 的 Podfile 有一份可直接抄的实现。

标定资源包名是 **`VideoProcessSDKResources.bundle`**，不能改。隐私清单在 **`BSTEngine.bundle`**。

## 用法

```swift
import BSTEngine

if !BSTBundledResources.missingFileNames().isEmpty {
    // 标定文件没打进 App
}

BSTStabilizeProcessor.shared.process(request: request, progress: nil) { result in
    print(result.status, result.message)
}
```

模拟器上 `process` 返回失败。真机才跑防抖。`BSTLogEnabled` 是运行时开关，默认关闭。

细节见 [docs/USAGE.md](docs/USAGE.md)，隐私见 [docs/PRIVACY.md](docs/PRIVACY.md)。[Example/](Example/) 用 tag `0.1.2`。
