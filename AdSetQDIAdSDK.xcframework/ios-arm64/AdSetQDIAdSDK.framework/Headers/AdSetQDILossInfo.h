//
//  AdSetQDILossInfo.h
//  AdSetQDIAdSDK
//
//  Created by xuejingwei on 2025/8/26.
//

#import <Foundation/Foundation.h>
#import <AdSetQDIAdSDK/AdSetQDIAdEcpmInfo.h>

NS_ASSUME_NONNULL_BEGIN

typedef NS_ENUM(NSUInteger, AdSetQDILossReason) {
    /// Price lower than the winning bid. Reported by the media.
    AdSetQDILossReasonPriceLow = 1,
    /// Media-side request timeout.
    AdSetQDILossReasonMediaTimeout = 2,
    /// Media-side blocking caused by frequency, material, or competitor policy.
    AdSetQDILossReasonMediaBlocked = 3,
    /// Any other media-side loss reason.
    AdSetQDILossReasonOther = 4,

    /// @deprecated Use AdSetQDILossReasonPriceLow. Kept for source compatibility.
    AdSetQDILossToHigherBid __attribute__((deprecated("Use AdSetQDILossReasonPriceLow"))) = AdSetQDILossReasonPriceLow,
    /// @deprecated Use AdSetQDILossReasonPriceLow. Kept for source compatibility.
    AdSetQDILossToNormal __attribute__((deprecated("Use AdSetQDILossReasonPriceLow"))) = AdSetQDILossReasonPriceLow,
    /// @deprecated Use AdSetQDILossReasonPriceLow. Kept for source compatibility.
    AdSetQDILossToAuctionFloor __attribute__((deprecated("Use AdSetQDILossReasonPriceLow"))) = AdSetQDILossReasonPriceLow,
    /// @deprecated Use AdSetQDILossReasonOther. Cache expiry is reported internally by the SDK.
    AdSetQDILossToExpire __attribute__((deprecated("Use AdSetQDILossReasonOther"))) = AdSetQDILossReasonOther,
};

/// Source of the winning bidder for a loss report.
typedef NS_ENUM(NSUInteger, AdSetQDIAuctionSeatID) {
    AdSetQDIAuctionSeatIDUnknown = 0,
    AdSetQDIAuctionSeatIDThirdPartyADN = 1,
    AdSetQDIAuctionSeatIDSelfSaleAdvertiser = 2,
};

@interface AdSetQDILossInfo : NSObject

@property (nonatomic, assign) AdSetQDILossReason reason;
@property (nonatomic, assign) double winPrice;
@property (nonatomic, copy, nullable) NSString *networkName;
/// Used to replace when a winning seat is supplied. Only values 1 and 2 are valid.
@property (nonatomic, assign) AdSetQDIAuctionSeatID seatId;
@property (nonatomic, copy, nullable) NSDictionary *extraInfo;
@property (nonatomic, assign) AdSetQDIAdCurrencyType currencyType;

@end

NS_ASSUME_NONNULL_END
