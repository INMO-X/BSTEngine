# Privacy（BSTEngine）

## 本库清单

`BSTEngine/Resources/PrivacyInfo.xcprivacy`

| Key | 取值 |
|-----|------|
| `NSPrivacyTracking` | `false` |
| `NSPrivacyCollectedDataTypes` | 空。防抖在本地文件上完成，包装层不采集、不上报。 |
| `NSPrivacyAccessedAPITypes` | 空。包装层不调用 Required Reason API。 |

位置：每个 XCFramework 切片，以及 CocoaPods 的 `BSTEngine.bundle`（静态链接靠后者进 App）。

## 厂商库

`VideoProcessSDK.framework` 自带隐私清单，随动态库嵌入 App，宿主重新签名。`BSTVideoStab.framework` 没有清单。不要为本库没调用的厂商 API 填写原因码。

视频文件由宿主传入路径。相册权限由宿主声明。
