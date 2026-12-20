#pragma once

// Semantic board-capability flags.
//
// Application code should test what a board can *do* (BOARD_HAS_TOUCH) rather
// than what hardware it *is* (CONFIG_BOARD_TIDBYT_GEN2). Adding a board that
// shares a capability then means editing this one file instead of hunting down
// every scattered `#if CONFIG_BOARD_*` disjunction.
//
// Each flag expands to a literal 0 or 1 so it is usable in both `#if` and
// runtime expressions. We deliberately avoid `#define BOARD_HAS_X
// defined(CONFIG_...)`: using `defined` inside a macro that is later evaluated
// by `#if` is undefined behavior in the C preprocessor.

#include "sdkconfig.h"

// Capacitive touch pad. Currently the Tidbyt Gen2 only.
#if CONFIG_BOARD_TIDBYT_GEN2
#define BOARD_HAS_TOUCH 1
#else
#define BOARD_HAS_TOUCH 0
#endif

// Boards that expose the G/B channel swap as a user-settable portal option.
// The portal only saves swap_colors where it shows the checkbox, so boards
// without it keep their compiled-in CONFIG_SWAP_COLORS default.
//
// NOTE: display.cpp also honors swap_colors on WAVESHARE_S3, which does not
// surface the checkbox: whether that panel actually has the quirk is an open
// hardware question tracked in design doc 013.
#if CONFIG_BOARD_TIDBYT_GEN1 || CONFIG_BOARD_MATRIXPORTAL_S3 || \
    CONFIG_BOARD_MATRIXPORTAL_S3_WIDE || CONFIG_BOARD_TRONBYT_S3
#define BOARD_HAS_SWAP_COLORS 1
#else
#define BOARD_HAS_SWAP_COLORS 0
#endif

// Board model name reported in mDNS TXT records, client_info and the local
// REST API. Matches the build target name (sdkconfig.defaults.<name>), which
// is what the server and tooling key on.
#if defined(CONFIG_BOARD_TIDBYT_GEN1)
#define BOARD_MODEL_NAME "tidbyt-gen1"
#elif defined(CONFIG_BOARD_TIDBYT_GEN2)
#define BOARD_MODEL_NAME "tidbyt-gen2"
#elif defined(CONFIG_BOARD_TRONBYT_S3)
#define BOARD_MODEL_NAME "tronbyt-s3"
#elif defined(CONFIG_BOARD_TRONBYT_S3_WIDE)
#define BOARD_MODEL_NAME "tronbyt-s3-wide"
#elif defined(CONFIG_BOARD_PIXOTICKER)
#define BOARD_MODEL_NAME "pixoticker"
#elif defined(CONFIG_BOARD_MATRIXPORTAL_S3)
#define BOARD_MODEL_NAME "matrixportal-s3"
#elif defined(CONFIG_BOARD_MATRIXPORTAL_S3_WIDE)
#define BOARD_MODEL_NAME "matrixportal-s3-wide"
#elif defined(CONFIG_BOARD_WAVESHARE_S3)
#define BOARD_MODEL_NAME "waveshare-s3"
#else
#error "Unknown board: add its model name to board_caps.h"
#endif
