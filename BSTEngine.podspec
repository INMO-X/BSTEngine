#
# Binary pod. Copied to the public repo as BSTEngine.podspec.
# VideoProcessSDK / BSTVideoStab are vendor device-only dylibs. They are not
# merged into the static archive.
#
Pod::Spec.new do |s|
  s.name             = 'BSTEngine'
  s.version          = '0.1.2'
  s.summary          = 'INMO BST video stabilization wrapper (static XCFramework)'
  s.description      = <<-DESC
  BST 视频防抖静态二进制。厂商 VideoProcessSDK / BSTVideoStab 仅 iphoneos arm64，
  作为独立动态 framework 随包分发，不合并进本静态库。标定包名必须是
  VideoProcessSDKResources.bundle。
                       DESC

  s.license          = { :type => 'MIT', :file => 'LICENSE' }
  s.author           = { 'jiangqi' => 'jiangqi@inmo.com' }
  s.homepage         = 'https://github.com/INMO-X/BSTEngine'
  s.source           = { :git => 'https://github.com/INMO-X/BSTEngine.git', :tag => s.version.to_s }

  s.ios.deployment_target = '15.0'
  s.swift_version    = '5.0'
  s.static_framework = true

  s.vendored_frameworks = [
    'XCFrameworks/BSTEngine.xcframework',
    'Frameworks/VideoProcessSDK.framework',
    'Frameworks/BSTVideoStab.framework'
  ]

  s.frameworks = %w[
    Foundation UIKit CoreLocation CoreMedia CoreVideo
    VideoToolbox AudioToolbox AVFoundation Accelerate ImageIO CoreGraphics Security
  ]
  s.libraries = %w[c++ z bz2 iconv]

  s.resources = 'BSTEngine/Resources/VideoProcessSDKResources.bundle'
  s.resource_bundles = {
    'BSTEngine' => ['BSTEngine/Resources/PrivacyInfo.xcprivacy']
  }

  s.pod_target_xcconfig = {
    'OTHER_LDFLAGS' => '$(inherited) -ObjC'
  }
end
