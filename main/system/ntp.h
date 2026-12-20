#pragma once

#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

#define NTP_TIMEZONE_MAX_LEN 64
#define NTP_SERVER_MAX_LEN 64
#define NTP_DEFAULT_SERVER "pool.ntp.org"

/// Load NVS config, set initial TZ, register WiFi event handlers.
void ntp_init(void);

/// Check if time has been synchronized via SNTP.
bool ntp_is_synced(void);

/// Force a time re-sync (restarts SNTP).
void ntp_sync(void);

void ntp_set_auto_timezone(bool enabled);
bool ntp_get_auto_timezone(void);

void ntp_set_fetch_tz_on_boot(bool enabled);
bool ntp_get_fetch_tz_on_boot(void);

/// Set timezone by IANA name (e.g. "America/New_York"). Disables auto_timezone.
void ntp_set_timezone(const char* timezone);
/// Copy the IANA timezone name into out (NUL-terminated, truncated to len).
void ntp_get_timezone(char* out, size_t len);

/// Set the primary NTP server. An empty name restores NTP_DEFAULT_SERVER.
void ntp_set_server(const char* server);
/// Copy the primary NTP server name into out (NUL-terminated, truncated).
void ntp_get_server(char* out, size_t len);

#ifdef __cplusplus
}
#endif
