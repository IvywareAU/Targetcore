# Ivyware.TargetCore

Targetcore is a peer-to-peer networking and messaging library for native C and C++ on
Windows. You give a hub an address such as `Demo.Receiver`; messages posted to it
arrive in your callback. Targetcore routes messages between threads, processes and
machines over TCP sockets (IPv4 and IPv6), with no separate broker.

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
