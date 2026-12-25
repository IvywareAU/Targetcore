# Ivyware.TargetCore

Targetcore is a peer-to-peer networking and messaging library for native C and C++ on
Windows. You give a hub an address such as `Demo.Receiver`; messages posted to it
arrive in your callback. Targetcore routes messages between threads, processes and
machines over TCP sockets (IPv4 and IPv6) or local named pipes, with no separate broker.

This package contains its flat C API: headers, import library, DLL and PDB for x64,
Debug and Release.

```c
#include <stdio.h>
#include <Targetcore_c.h>

int main(void)
{
    P2PeerMsgHandle msg = p2peermsg_create_full_u8("Demo.Sender", "Demo.Receiver", "Hello", "hi", 3);
    if (!msg) return 1;
    printf("from %s\n", p2peermsg_get_source_u8(msg));
    printf("to %s\n", p2peermsg_get_destin_u8(msg));
    p2peermsg_destroy(msg);
    return 0;
}
```

## Requirements

- **x64 only.** Other platforms stop the build with an error.
- **Visual Studio C++ projects (`.vcxproj`).** The package adds the include folder
  and import library, and copies `Targetcore.dll` and its PDB beside your program.
- **Ivyware.Msgcore** comes with it, at the exact version Targetcore was built
  with. Update the two together.
- **Release builds** need the x64 Visual C++ Redistributable on the target machine,
  because both DLLs use the shared C++ runtime.
- **Debug builds** need the debug runtime, so they run only where Visual
  Studio is installed.

## Rules

- Load only one copy of Targetcore in a process.
- Call `targetcore_startup` once before you run a hub, and `targetcore_cleanup` at
  the end.
- A hub calls your callback on its own thread. Copy what you need and return
  quickly; the pointers are valid only during the call.
- Hubs require authentication by default. Turn it off with
  `p2peerhub_require_auth(hub, 0)` only for hubs that never leave the process.
  "Two programs over a named pipe" below shows how to skip it for links that stay on
  one machine, and refuse all others.
- Text returned by a `_u8` function is valid until the next such call on the same
  thread.
- The C API in `Targetcore_c.h` is the only supported surface of this package. The
  DLL also exports C++ classes; those may change without notice.

## Receiving messages

```c
#include <stdio.h>
#include <Targetcore_c.h>

static int on_message(void* ctx, const char* src, const char* dst,
                      const char* id, const void* data, int64_t size)
{
    (void)ctx; (void)size;
    printf("%s -> %s: %s \"%s\"\n", src, dst, id, (const char*)data);
    return 1;   /* handled */
}

int main(void)
{
    P2PeerHubHandle hub;
    targetcore_startup(4);
    hub = p2peerhub_create_u8("Demo.Receiver");
    p2peerhub_set_sink_u8(hub, on_message, NULL);
    p2peerhub_require_auth(hub, 0);   /* in-process only */
    p2peerhub_spawn_hub(hub);

    /* The hub owns the message once it is posted. */
    p2peerhub_post_msg(hub, p2peermsg_create_full_u8("Demo.Sender", "Demo.Receiver", "Hello", "hi", 3));
    puts("Press Enter to stop");
    getchar();

    p2peerhub_close_hub(hub);
    p2peerhub_set_sink_u8(hub, NULL, NULL);
    p2peerhub_destroy(hub);
    targetcore_cleanup();
    return 0;
}
```

## Two programs over a named pipe

New in 4.1.0. Start this program with no arguments, then start a second copy with the
argument `send`:

```c
#include <stdio.h>
#include <string.h>
#include <Targetcore_c.h>

#define PIPE_NAME "\\\\.\\pipe\\TargetcoreDemo"

static int on_message(void* ctx, const char* src, const char* dst,
                      const char* id, const void* data, int64_t size)
{
    (void)ctx; (void)size;
    printf("%s -> %s: %s \"%s\"\n", src, dst, id, (const char*)data);
    return 1;
}

int main(int argc, char** argv)
{
    int send = argc > 1 && strcmp(argv[1], "send") == 0;
    P2PeerHubHandle hub;
    P2PeerConPipeHandle pipe;

    targetcore_startup(4);
    hub = p2peerhub_create_u8(send ? "Demo.Sender" : "Demo.Receiver");
    p2peerhub_set_sink_u8(hub, on_message, NULL);

    /* Only links that stay on this machine, and those need no keys. */
    p2peerhub_require_trust_at_least(hub, 1);
    p2peerhub_set_link_policy(hub, 1, 1);
    p2peerhub_set_link_policy(hub, 2, 1);
    p2peerhub_spawn_hub(hub);

    /* The hub owns the connection once it is posted. */
    pipe = send ? p2peerconpipe_client_factory_u8("Demo.Receiver", PIPE_NAME)
                : p2peerconpipe_service_factory_u8("Demo.*", PIPE_NAME);
    p2peerhub_post_con(hub, pipe, 0);

    puts(send ? "Press Enter to send" : "Press Enter to stop");
    getchar();
    if (send) {
        p2peerhub_post_msg(hub, p2peermsg_create_full_u8("Demo.Sender", "Demo.Receiver", "Hello", "hi", 3));
        puts("Press Enter to stop");
        getchar();
    }

    p2peerhub_destroy(hub);
    targetcore_cleanup();
    return 0;
}
```

- **The name** is `\\.\pipe\` and one more part. Pipes on other machines are refused.
- **Who can connect:** the account that created the pipe, LocalSystem and
  Administrators. A Windows service that ordinary users' programs connect to must call
  `p2peerconpipe_set_sddl_u8` on its connection before posting it.
- **Programs that do not trust each other** should keep authentication on: leave out
  the three "only links" lines, and give each hub a key and an allow-list with
  `p2peerhub_provision_auth` and `p2peerhub_set_allow_list`.
- **Start order does not matter.** The client tries every second until the pipe exists,
  and connects again after the other program restarts.

For TCP, use `p2peerconwsa_client_factory_u8` and `p2peerconwsa_service_factory_u8`.

### The "requires sealing" warning

When a hub starts, it may print this:

```
P2PeerHub(Demo.Receiver) requires sealing and holds no agreement key
```

It is a warning, not an error: the hub is running, and the example above works.
Sealing encrypts the body of a message that travels through another hub, so that only
the receiving hub can read it. It is on by default, and without an agreement key a
hub cannot open a body sealed to it.

- **Hubs that talk to other processes or machines:** give the hub a key with
  `p2peerhub_set_agreement_key` before you start it.
- **Hubs that never leave the process:** call `p2peerhub_require_seal(hub, 0)` before
  you start the hub, and the warning goes away.

## Licence

Apache License 2.0. The DLL contains OpenSSL's libcrypto, also under Apache 2.0. See
the `licenses` folder in the package.
Source: https://github.com/IvywareAU/Targetcore
