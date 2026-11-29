/*
 * zeg_web_gateway — C ABI for the zeg web gateway static library.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 huahl
 *
 * Licensed under the MIT license (SPDX tag above; the full text is in
 * include/LICENSE of this repository) so that third parties can embed or
 * reimplement the ABI freely. The library it describes is licensed separately;
 * this header alone grants no rights to it.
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

#define ZEG_WEB_GATEWAY_ABI_VERSION 3u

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
    /* v3: live WebSocket cap for the whole gateway (0 = unlimited). The
     * portal's plan sets it via `zeg web --login` -> config.kdl. */
    uint32_t max_connections;
    uint32_t _pad3;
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

/* frpc.toml written by the library. `key_path` non-NULL means "encrypt at
 * rest": the library loads (or creates) the 32-byte key itself, so the raw key
 * never crosses this boundary. `key_path` NULL keeps the historical plaintext
 * file (`zeg web --install`) and its `.bak` rule. */
typedef struct ZegWebGatewayTunnel {
    uint32_t abi_version;
    uint32_t struct_size;
    const ZegWebGatewayHost *host;
    const char *path;
    const char *key_path;       /* NULL = plaintext */
    const char *ad_uid;         /* AAD tenant; ignored when key_path is NULL */
    const char *server_addr;
    const char *bootstrap_token;
    const char *local_ip;
    const char *domain;
    const char *location;
    const char *user;
    const char *user_token;
    uint16_t server_port;
    uint16_t local_port;
    uint16_t remote_port;
    uint8_t mode;               /* 0 = tcp, 1 = http */
    uint8_t tls;
    uint8_t force;
    uint8_t _pad[3];
} ZegWebGatewayTunnel;

/* Flags of ZegWebGatewayLoginReply. */
#define ZEG_WEB_LOGIN_GATEWAY_AUTH 1u
#define ZEG_WEB_LOGIN_PREVIOUS_KEY 2u

/* Fixed-size sink for zeg_web_gateway_login_reply(); every field is
 * NUL-terminated and the call fails instead of truncating. Keep in sync with
 * src/lib.zig (sizeof == 2380). */
typedef struct ZegWebGatewayLoginReply {
    uint32_t struct_size;
    uint32_t flags;
    uint16_t server_port;
    uint16_t _pad;
    char user_id[64];
    char path[256];
    char frp_server[256];
    char frp_domain[256];
    char frp_location[256];
    char bootstrap_token[512];
    char tenant_token[512];
    char kid[64];
    char key[64];
    char prev_kid[64];
    char prev_key[64];
    /* Per-account terminal cap from the portal (0 = not advertised). */
    uint16_t max_sessions;
    uint16_t _pad2;
} ZegWebGatewayLoginReply;

/* Flags of ZegWebGatewayCredential. */
#define ZEG_WEB_CREDENTIAL_ENCRYPTED 1u

/* `~/.local/share/zeg/frp/credential.json` (the tenant token). With a key it is
 * a ZEGS1 envelope like `frpc.toml`; plaintext files from older releases are
 * still read and rewritten encrypted on the next `zeg web --login`.
 * `sizeof == 1872`. */
typedef struct ZegWebGatewayCredential {
    uint32_t struct_size;
    uint32_t flags;
    int64_t issued_at;
    char portal[512];
    char user[64];
    char path[256];       /* /user/<uid> */
    char token[512];      /* tenant token (hex) */
    char frpc_bin[512];
} ZegWebGatewayCredential;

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

/* ---- v3: tunnel config, encrypted at rest, login wire format ------------ */

/* `GET <base>/preflight?session=<name>` (documented here because the page
 * depends on it): JSON `{ok, code, message, action, limit, current, sessions}`
 * with codes `session_missing|bad_session|channel_off|signed_auth_required|
 * bad_token|session_not_running|too_many_connections`. Same checks as the
 * WebSocket upgrade, so the page can show a readable modal. */

/* 0 = written, 1 = kept as-is, 2 = error. */
int zeg_web_gateway_tunnel_write(const ZegWebGatewayTunnel *config);
/* 1 = the file is a ZEGS1 envelope, 0 = plaintext/absent, -1 = error. */
int zeg_web_gateway_tunnel_encrypted(const char *path);
/* Decrypt `config_path` and return an fd frpc can read. On success returns the
 * fd (>= 0), copies the `-c` argument ("/proc/self/fd/N" or a temp path) and,
 * on macOS/FreeBSD only, the temp path to unlink after frpc parsed it (the host
 * waits ~1s and deletes it). Returns -1 on error. */
int zeg_web_gateway_tunnel_secret_fd(const char *config_path,
                                     const char *key_path,
                                     const char *uid,
                                     char *arg_out, size_t arg_cap,
                                     char *cleanup_out, size_t cleanup_cap);
/* 0 on success. `prev_*` may be NULL/empty for a non-rotating key. */
int zeg_web_gateway_gateway_auth_write(const char *path,
                                       const char *kid, const char *key,
                                       const char *prev_kid,
                                       const char *prev_key);
/* Length written, or 0. */
size_t zeg_web_gateway_local_dial_ip(const char *bind_ip, char *out,
                                     size_t cap);
/* Default paths shared with the host CLI; the length written, or 0. */
size_t zeg_web_gateway_default_key_path(char *out, size_t cap);
size_t zeg_web_gateway_default_tunnel_path(char *out, size_t cap);
size_t zeg_web_gateway_default_credential_path(char *out, size_t cap);
size_t zeg_web_gateway_default_gateway_auth_path(char *out, size_t cap);

/* credential.json: 0 on success, 1 on error. `key_path` NULL writes/reads a
 * plaintext file; otherwise the same 32-byte key as the tunnel config is
 * loaded (or created) inside the library. */
int zeg_web_gateway_credential_write(const char *file_path,
                                     const char *key_path,
                                     const char *portal, const char *user,
                                     const char *user_path, const char *token,
                                     int64_t issued_at, const char *frpc_bin);
/* 0 on success, 1 on error (missing, corrupt, wrong key). */
int zeg_web_gateway_credential_read(const char *file_path,
                                    const char *key_path,
                                    ZegWebGatewayCredential *out);
/* `<portal><path>` from the credential, or 0 when unreadable. */
size_t zeg_web_gateway_credential_public_url(const char *file_path,
                                             const char *key_path,
                                             char *out, size_t cap);

/* `POST /api/frp/login` request body; the length written, or 0. */
size_t zeg_web_gateway_login_body(const char *user, const char *token,
                                  char *out, size_t cap);
/* Parse the portal reply into fixed-size fields. 0 on success, 1 on error. */
int zeg_web_gateway_login_reply(const char *json, ZegWebGatewayLoginReply *out);

#ifdef __cplusplus
}
#endif

#endif /* ZEG_WEB_GATEWAY_H */
