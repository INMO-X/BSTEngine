#import <Foundation/Foundation.h>
#include <stdatomic.h>


// 对外返回码
const static int SUCCESS = 0;                       // 处理成功
const static int ERR_UNKNOWN = -1;                  // 未知内部错误，需要结合日志分析
const static int ERR_BUSY = -2;                     // 当前已有处理任务在执行
const static int ERR_NOINIT = -3;                   // SDK 未初始化
const static int ERR_INVALID_INPUT = -4;            // 输入路径或参数无效
const static int ERR_SDKSTOP = -5;                  // 用户主动取消处理
const static int ERR_CFGPARSE = -6;                 // videoCfg/gyroCfg 解析失败
const static int ERR_BACKGROUND = -7;               // 切后台触发硬编解码中断，内部用于切软编
const static int ERR_STORAGESPACE = -8;             // 手机存储空间不足
const static int ERR_NEED_RESTART = -9;             // 编码器严重错误，需要重启编解码
const static int ERR_VIDEOFILE = -11;               // 视频文件或者路径错误
const static int ERR_BINFILE = -12;                 // bin 文件或者路径错误
const static int ERR_GYROFILE = -13;                // gyro 文件或者路径错误

const static int ERR_VIDEO_DECODER_INIT = -21;      // 视频解码器初始化失败
const static int ERR_VIDEO_DECODER_PROCESS = -22;   // 视频解码器处理失败
const static int ERR_VIDEO_DECODER_RELEASE = -23;   // 视频解码器释放失败
const static int ERR_VIDEO_FORMAT = -24;            // 视频文件格式错误
const static int ERR_VIDEOFRAME = -25;              // 视频输入文件只有 1 帧或小于 1 帧

const static int ERR_AUDIO_DECODER_INIT = -31;      // 音频解码器初始化失败
const static int ERR_AUDIO_DECODER_PROCESS = -32;   // 音频解码器处理失败
const static int ERR_AUDIO_DECODER_RELEASE = -33;   // 音频解码器释放失败
const static int ERR_AUDIO_FORMAT = -34;            // 音频文件格式错误

const static int ERR_ENCODER_INIT = -41;            // 编码器初始化失败
const static int ERR_ENCODER_PROCESS = -42;         // 编码器处理失败
const static int ERR_ENCODER_RELEASE = -43;         // 编码器释放失败
const static int ERR_OUTPUT_FILE = -44;             // 输出文件创建或封装失败

NS_ASSUME_NONNULL_BEGIN

/// SDK 支持的输出分辨率档位。
typedef NS_ENUM(NSInteger, VPSOutputSize) {
    VPSOutputSize3840x2160 = 0,
    VPSOutputSize2080x1560 = 1,
    VPSOutputSize1920x1080 = 2,
};

/// 视频处理的终态。
typedef NS_ENUM(NSInteger, VPSProcessStatus) {
    VPSProcessStatusSucceeded = 0,
    VPSProcessStatusFailed = 1,
    VPSProcessStatusCancelled = 2,
};

/// 非致命音频降级的稳定 warning code。
typedef NS_ENUM(NSInteger, VPSProcessWarningCode) {
    VPSProcessWarningCodeAudioClipFailed = 1,
    VPSProcessWarningCodeUnsupportedAudioFormat = 2,
    VPSProcessWarningCodeAudioDecoderInitializationFailed = 3,
    VPSProcessWarningCodeAudioProcessingFailed = 4,
};

/// 非致命处理警告。对象创建后不可变。
@interface VPSProcessWarning : NSObject
@property (nonatomic, readonly) VPSProcessWarningCode code;
@property (nonatomic, copy, readonly) NSString *message;
- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;
@end

/// 单次处理的不可变终态结果。
@interface VPSProcessResult : NSObject
@property (nonatomic, readonly) VPSProcessStatus status;
@property (nonatomic, readonly) int errorCode;
@property (nonatomic, copy, readonly) NSString *message;
@property (nonatomic, copy, readonly) NSString *outputPath;
@property (nonatomic, readonly) BOOL audioIncluded;
@property (nonatomic, copy, readonly) NSArray<VPSProcessWarning *> *warnings;
- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;
@end

/// 单次视频处理请求。路径均为文件全路径，outputPath 必须包含文件名。
@interface VPSProcessRequest : NSObject
@property (nonatomic, copy) NSString *videoPath;
@property (nonatomic, copy, nullable) NSString *audioPath;
@property (nonatomic, copy) NSString *videoCfgPath;
@property (nonatomic, copy) NSString *gyroCfgPath;
@property (nonatomic, copy) NSString *outputPath;
@property (nonatomic, assign) VPSOutputSize outputSize;
@end


@interface VideoProcessSDK : NSObject


/**
 * 获取SDK单例
 */
+ (instancetype)sharedInstance;

/**
 * 初始化SDK，初始化后可以多次调用process函数，
 * @param logEnabled log开关，TRUE/FALSE 打开/关闭
 * @return 是否初始化成功
 */
- (BOOL)initVideoSDK:(BOOL)logEnabled;

/**
 * 释放SDK，释放后需要重新初始化才能调用process
 */
- (void)uninitVideoSDK;

/**
 * 处理主流程（同步阻塞）。返回值始终等于 completion result.errorCode。
 * @param request 视频处理请求
 * @param progress 处理进度回调（0-100）
 * @param completion 完成回调；成功也可能携带 warnings
 */
- (int)processWithRequest:(VPSProcessRequest *)request
                 progress:(nullable void(^)(int progress))progress
               completion:(nullable void(^)(VPSProcessResult *result))completion;

/**
 * 取消任务处理
 */
- (void)cancelProcess;

/**
 * 设置算法开关，调试接口
 */
- (void)setAlgoEnabled:(BOOL)algoEnabled;
@end

NS_ASSUME_NONNULL_END
