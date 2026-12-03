//
//  AdSetQDIBaseAd.h
//  AdSetQDIAdSDK
//
//  Created by xuejingwei on 2025/8/5.
//

#import <Foundation/Foundation.h>
#import <AdSetQDIAdSDK/AdSetQDIPublicLoadingDelegate.h>
#import <AdSetQDIAdSDK/AdSetQDIAdFormatDefine.h>
#import <AdSetQDIAdSDK/AdSetQDIAdRequest.h>
#import <AdSetQDIAdSDK/AdSetQDIAd.h>
#import <AdSetQDIAdSDK/AdSetQDIWinInfo.h>
#import <AdSetQDIAdSDK/AdSetQDILossInfo.h>

NS_ASSUME_NONNULL_BEGIN

@class UIViewController;

FOUNDATION_EXPORT NSString * const kAdSetQDIS2SAdmPayloadKey;

@interface AdSetQDIBaseAd : NSObject

@property (nonatomic, copy, nullable) NSString *placementId;
@property (nonatomic, strong, nullable) NSDictionary *extra;
@property (nonatomic, weak, nullable) id<AdSetQDIPublicLoadingDelegate> loadDelegate;
@property (nonatomic, weak, nullable) UIViewController *showViewController;
@property (nonatomic, strong, nullable) NSDictionary *adSourceExtra;

@property (nonatomic, strong, nullable) AdSetQDIAdRequest *adRequest;

/// Controls the dispatch queue for these loading callbacks:
/// - `- (void)onAdLoaded:(AdSetQDIBaseAd *)item;`
/// - `- (void)onAdLoadFail:(AdSetQDIBaseAd *)item error:(NSError *)error;`
/// - `- (void)onAdLoaded:(AdSetQDISplashAd *)item isTimeout:(BOOL)isTimeout;` (Splash only)
/// The default value is `NO`: callbacks are dispatched asynchronously on the SDK background loading queue.
/// Set to `YES` to dispatch these callbacks asynchronously on the main queue. UIView-based delegates and Native/Banner UI callback paths remain on the main queue.
/// Configure this property before calling `load`. Changes after loading starts are unsupported and may cause thread-safety issues.
@property (nonatomic, assign) BOOL callbackOnMainThread;

/// generate params for adx
+ (void)generateHBParamWithExtraDic:(nullable NSDictionary *)extraDic
                             format:(AdSetQDIAdFormat)format
                           complete:(nonnull void(^)(NSDictionary *headerBiddingParams))complete;

+ (void)requestS2SBuyerUidWithPlacementId:(nonnull NSString *)placementId
                                     extra:(nullable NSDictionary *)extra
                                completion:(nonnull void (^)(NSString *_Nullable buyerUid, NSError *_Nullable error))completion;

+ (void)forceCloseAdIfNeeded;

- (instancetype)initAdWithPlacementId:(nonnull NSString *)placementId;

- (instancetype)initAdWithPlacementId:(nonnull NSString *)placementId extra:(nullable NSDictionary *)extra;

- (void)load;

- (void)loadAdWithExtraDic:(nonnull NSDictionary *)ExtraDic;

/// check ads is ready
- (BOOL)isReady;
/// send win
- (void)notifyWin:(AdSetQDIWinInfo *)winInfo;
/// send loss
- (void)notifyLoss:(AdSetQDILossInfo *)lossInfo;
/// destroy show info
- (void)destroy;
/// ads expired time
- (nullable NSDate *)getExpirationTimestamp;

- (nullable AdSetQDIAd *)getAdSetQDIAd;

- (BOOL)readyFilledWithExtraDic:(NSDictionary *)extraDic;

@end

NS_ASSUME_NONNULL_END
