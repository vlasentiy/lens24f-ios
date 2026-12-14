//
//  Lens24.h
//  Lens24
//

#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>
#import <Lens24/Lens24Result.h>

extern NSString * _Nonnull const WOCardNumber;
extern NSString * _Nonnull const WOExpDate;
extern NSString * _Nonnull const WOHolderName;
extern NSString * _Nonnull const WOHolderNameRaw;
extern NSString * _Nonnull const WONumberConfidences;
extern NSString * _Nonnull const WOHolderNameConfidences;
extern NSString * _Nonnull const WOExpDateConfidences;
extern NSString * _Nonnull const WOCardImage;
extern NSString * _Nonnull const WOPanRect;
extern NSString * _Nonnull const WODateRect;
extern NSString * _Nonnull const WONumberSamples;
extern NSString * _Nonnull const WODateSamples;
extern NSString * _Nonnull const WOHolderSamples;

typedef NS_ENUM(NSUInteger, Lens24ResultMode) {
    Lens24ResultModeAsync, // Recognized data will be return separatley. First time returned number and exiration, after name
    Lens24ResultModeSync, // All recognized data will be return at one time.
};

typedef NS_OPTIONS(NSUInteger, Lens24DataMode) {
    Lens24DataModeNone = 0,
    Lens24DataModeNumber = 1,
    Lens24DataModeDate = 2,
    Lens24DataModeName = 4,
    Lens24DataModeGrabCardImage = 8
};

extern NSErrorDomain _Nonnull const Lens24ErrorDomain;

typedef NS_ERROR_ENUM(Lens24ErrorDomain, Lens24ErrorCode) {
    /// One or more recognition models or cascades failed to load. Recognition is disabled.
    Lens24ErrorCodeModelLoadFailed = 1,
    /// The user denied or restricted camera access.
    Lens24ErrorCodeCameraAccessDenied = 2,
    /// The capture device could not be opened.
    Lens24ErrorCodeCameraUnavailable = 3,
    /// License key rejected during `setLicenseKey:` (malformed, bad signature, expired, bundle mismatch).
    Lens24ErrorCodeLicenseInvalid = 4,
    /// Scan refused (evaluation ended, license invalid, or expired).
    Lens24ErrorCodeLicenseRequired = 5,
};

@protocol Lens24PlatformDelegate;

@interface Lens24 : NSObject

/// Validates and stores a production license key for this app bundle id. Pass nil to clear.
+ (BOOL)setLicenseKey:(NSString * _Nullable)licenseKey error:(NSError * _Nullable * _Nullable)error NS_SWIFT_NAME(setLicenseKey(_:));

/// Returns whether card scanning is allowed (licensed or active evaluation). Sets `error` when denied.
+ (BOOL)verifyScanAccess:(NSError * _Nullable * _Nullable)error NS_SWIFT_NAME(verifyScanAccess());

/// YES when no Lens24 instance is tearing down the shared capture session (safe to present another scanner).
+ (BOOL)isGlobalCameraSessionIdle NS_SWIFT_NAME(isGlobalCameraSessionIdle());

- (instancetype _Nonnull)initWithDelegate:(id<Lens24PlatformDelegate> _Nonnull)delegate resultMode:(Lens24ResultMode)resultMode container:(UIView * _Nonnull)container frameColor:(UIColor * _Nonnull)frameColor;

- (instancetype _Nonnull)initWithDelegate:(id<Lens24PlatformDelegate> _Nonnull)delegate recognizerMode:(Lens24DataMode)recognizerMode resultMode:(Lens24ResultMode)resultMode container:(UIView * _Nonnull)container frameColor:(UIColor * _Nonnull)frameColor;

@property (nonatomic, weak, nullable) id<Lens24PlatformDelegate> delegate;

/// Color of the scanning frame corners and detection edge highlights.
/// Same role as Android `ScanCardIntent.Builder.setMainColor`. Default is whatever was passed to `init`.
@property (nonatomic, strong, nonnull) UIColor *frameColor;

/// When YES (default), plays a success haptic on completed recognition.
@property (nonatomic, assign) BOOL vibrationEnabled;

/// NO when model deployment failed; recognition will never produce a result.
@property (nonatomic, readonly) BOOL isRecognitionAvailable;

- (void)startCamera;

- (void)startCameraWithOrientation:(UIInterfaceOrientation)orientation;

- (void)stopCamera;

- (void)pauseRecognizer;

- (void)resumeRecognizer;

- (void)setOrientation:(UIInterfaceOrientation)orientation;

- (void)turnTorchOn:(BOOL)on withValue:(float)value;

@end

@protocol Lens24PlatformDelegate <NSObject>

- (void)lens24:(Lens24 * _Nonnull)lens24 didRecognize:(Lens24Result * _Nonnull)result;

@optional
/// Called when torch is enabled/disabled by the recognizer (e.g. low-light auto torch).
- (void)lens24:(Lens24 * _Nonnull)lens24 torchStatusDidChange:(BOOL)isOn;

/// Called on the main thread when the scanner cannot operate: models failed to load,
/// or camera access is unavailable. Without this the camera shows a live preview that
/// silently never recognizes anything.
- (void)lens24:(Lens24 * _Nonnull)lens24 didFailWithError:(NSError * _Nonnull)error;

@end
