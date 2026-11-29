/*
 * zeg_web_gateway — C ABI for the zeg web gateway static library.
 *
 * The library is linked into `zeg` as a `.a`; no Zig type crosses this
 * boundary. Strings are NUL-terminated UTF-8 and borrowed for the duration of
 * the call (the library copies anything it keeps). Host callbacks are optional;
 * when they are absent the library uses libc and stderr.
 */
#ifndef ZEG_WEB_GATEWAY_H
#define ZEG_WEB_GATEWAY_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define ZEG_WEB_GATEWAY_ABI_VERSION 2u

typedef struct ZegWebGatewayHost {
    uint32_t abi_version;
    void *ctx;
    void *(*alloc)(void *ctx, size_t size, size_t alignment);
    void (*free)(void *ctx, void *ptr, size_t size, size_t alignment);
    void (*log)(void *ctx, int level, const char *msg, size_t len);
} ZegWebGatewayHost;

typedef struct ZegWebGatewayConfig {
    uint32_t abi_version;
    uint32_t struct_size;
    const ZegWebGatewayHost *host;
    const char *ip;
    uint16_t port;
    uint16_t _pad;
    const char *socket_dir;
    const char *token_dir;      /* session token store; NULL = default */
    const char *auth_token_dir; /* login token store;  NULL = default */
    const char *state_dir;      /* cache/state dir;    NULL = default */
    const char *public_url;
    const char *base_path;
    const char *exe_path;
    /* v2: signed portal auth (`X-Zeg-Auth`). auth_keys is `kid:key` entries
     * separated by newline/comma (base64url, no padding); NULL/empty = legacy.
     * require_signed_auth != 0 makes the portal shortcut require the MAC. */
    const char *auth_keys;
    const char *trusted_proxy_cidrs;
    uint8_t require_signed_auth;
    uint8_t _pad2[7];
} ZegWebGatewayConfig;

typedef struct ZegWebGatewaySessionConfig {
    uint32_t abi_version;
    uint32_t struct_size;
    const ZegWebGatewayHost *host;
    const char *ip;
    uint16_t port;
    uint16_t _pad;
    const char *auth_token;
    const char *session_name;
    const char *auth_token_dir;
    const char *state_dir;
    void *client_ctx;
    /* Return 0 and fill client_id/route_fd on success. */
    int (*start_client)(void *client_ctx, uint16_t *client_id, int32_t *route_fd);
} ZegWebGatewaySessionConfig;

typedef struct ZegWebGatewayState {
    uint16_t port;
    uint8_t has_public_url;
    uint8_t has_pid;
    uint32_t pid;
} ZegWebGatewayState;

/* ABI version compiled into the archive. */
uint32_t zeg_web_gateway_abi_version(void);

/* Blocking gateway run (installs SIGTERM/SIGINT handling). 0 = success. */
int zeg_web_gateway_run(const ZegWebGatewayConfig *config);

/* Background gateway. Returns an opaque handle, or NULL on failure. */
void *zeg_web_gateway_start(const ZegWebGatewayConfig *config);
void zeg_web_gateway_wait(void *gateway);
void zeg_web_gateway_stop(void *gateway);
void zeg_web_gateway_destroy(void *gateway);

/* Per-session listener used by the server's `start_web_server` action. */
void *zeg_web_gateway_session_create(const ZegWebGatewayHost *host);
int zeg_web_gateway_session_start(void *session, const ZegWebGatewaySessionConfig *config);
void zeg_web_gateway_session_stop(void *session);
void zeg_web_gateway_session_destroy(void *session);
int zeg_web_gateway_session_running(void *session);
uint16_t zeg_web_gateway_session_port(void *session);
/* Copies the bound IP into buf (NUL-terminated). Returns the length, or 0. */
size_t zeg_web_gateway_session_ip(void *session, char *buf, size_t cap);

/* Session token helpers (also used by the host CLI). `out` must be at least
 * 128 bytes; returns the token length, or 0 on failure. */
size_t zeg_web_gateway_load_or_create_token(const char *token_dir,
                                            const char *session,
                                            char *out, size_t cap);
int zeg_web_gateway_delete_session_token(const char *token_dir,
                                         const char *session);
int zeg_web_gateway_session_channel_on(const char *token_dir,
                                       const char *session);
void zeg_web_gateway_save_session_port(const char *state_dir,
                                       const char *session, uint16_t port);
/* Returns 1 when a gateway state file was read. Buffers receive NUL-terminated
 * strings; cap must be large enough (the call returns 0 otherwise). */
int zeg_web_gateway_read_state(const char *state_dir, ZegWebGatewayState *out,
                               char *ip, size_t ip_cap,
                               char *public_url, size_t public_url_cap);

#ifdef __cplusplus
}
#endif

#endif /* ZEG_WEB_GATEWAY_H */
