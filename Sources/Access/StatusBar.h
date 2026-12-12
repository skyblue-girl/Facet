// SPDX-License-Identifier: GPL-3.0-only
//
//  StatusBar.h
//  Builds the raw `StatusBarOverrideData` blob SpringBoard reads from
//  /var/mobile/Library/SpringBoard/statusBarOverrides.
//
//  The struct layout is taken from leminlimez/Nugget (GPL-3.0). We fill it with
//  the real C compiler, so the bitfield packing matches SpringBoard's own ABI
//  on arm64 — no hand-packing like Nugget's cross-platform CLI needs.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

/// Plain, bitfield-free config the Swift layer fills in. A flag of 0 leaves that
/// part of the status bar untouched.
typedef struct {
    int overrideCarrier;          char carrier[100];          // primary cellular name
    int overrideSecondaryCarrier; char secondaryCarrier[100]; // secondary SIM name
    int overrideTime;             char timeText[64];          // clock text
    int overrideBattery;          int batteryCapacity;        // 0–100 on the battery
    int overrideGSMBars;          int gsmBars;                // 0–4 primary signal bars
    int overrideSecondaryGSMBars; int secondaryGsmBars;       // 0–4 secondary signal bars
    int overrideWiFiBars;         int wifiBars;               // 0–3 Wi-Fi bars
    int overrideBreadcrumb;       char breadcrumb[256];       // the "← app" crumb title
} FacetStatusBarConfig;

/// Serialized `StatusBarOverrideData` for the given config, ready to write to
/// the statusBarOverrides file. An all-zero config yields a blob that overrides
/// nothing (i.e. clears Facet's changes).
NSData *FacetStatusBarOverrideData(FacetStatusBarConfig config);

/// Experiment: post a live time override through the private
/// UIStatusBarServer API, which (where permitted) updates SpringBoard
/// immediately instead of waiting for a respring to re-read the file.
/// Returns YES if the call was made; NO with an error string otherwise.
/// iOS 17+ is reported to restrict this API to SpringBoard itself, so on
/// a stock device this may be a no-op — that is what we are testing.
BOOL FacetPostLiveTimeOverride(NSString *timeText, NSString * _Nullable * _Nullable errorOut);

/// Size of the native struct, for sanity checks / diagnostics.
size_t FacetStatusBarOverrideDataSize(void);

/// Debug helper: decode a statusBarOverrides blob into readable fields.
NSDictionary *FacetStatusBarDescribe(NSData *data);

NS_ASSUME_NONNULL_END
