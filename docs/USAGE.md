# BSTEngine 接入

iOS 15+。厂商库只有真机 arm64。模拟器可以编译和跑资源检查，`process` 会失败。

```ruby
platform :ios, '15.0'
use_frameworks! :linkage => :static

target 'YourApp' do
  pod 'BSTEngine', :git => 'https://github.com/INMO-X/BSTEngine.git', :tag => '0.1.2'
end
```

模拟器链接需要从 `OTHER_LDFLAGS[sdk=iphonesimulator*]` 去掉 `VideoProcessSDK` 和 `BSTVideoStab`。不要保留 `$(inherited)`，否则未过滤的链接行会把真机 framework 又带回来。Example 的 Podfile 有一份可抄的实现。

资源包名固定为 `VideoProcessSDKResources.bundle`。

```swift
import BSTEngine

let missing = BSTBundledResources.missingFileNames()
// 空数组表示 2K/4K cfg 与 calib 都在包里

let request = BSTStabilizeRequest(
    videoPath: input,
    videoCfgPath: cfg,
    gyroCfgPath: gyro,
    outputPath: output,
    outputSize: .qhd2k)
BSTStabilizeProcessor.shared.process(request: request, progress: nil) { result in
    print(result.status, result.errorCode, result.message)
}
```

`BSTLogEnabled` 默认 false，需要时在启动处打开。这是运行时开关，不随宿主编译条件变化。
