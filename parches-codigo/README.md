# Parches de código — Kero Blaster v2.2 final

No hay parche sobre código upstream: Kero Blaster es comercial y el port es
un wrapper BYOF sobre el ejecutable Linux x86_64 escondido en el depot macOS
de Steam (292502), corrido con box64 + WestonPack. El código nuestro son el
lanzador (`package/KeroBlaster.sh`), el mapeo (`package/keroblaster/keroblaster.gptk`)
y estos cuatro shims x86_64, aquí en fuente completa:

| Fuente | Binario en el zip | Para qué |
|---|---|---|
| `kero-shim.c` | `keroblaster/shim/libkero-shim.so` | Símbolos SDL ausentes en el SDL envuelto de box64, ventana al panel, blit final encajado sin recorte (720x480 -> 640x427), dlclose ignorado, diagnóstico de salida |
| `fake-libpulse.c` | `keroblaster/shim/libpulse.so.0` | Pulse falso: miniaudio lo descarta limpio y pasa a ALSA |
| `fake-libasound.c` | `keroblaster/shim/fake/libasound.so.2` | ALSA nulo funcional sin sonido, fallback si la pasada real cae |
| `real-libasound.c` | `keroblaster/shim/real/libasound.so.2` | Wrapper al ALSA del firmware forzando RW sin mmap; devolvió el sonido en RG |

Compilar con `./build-shims.sh` en host x86_64 (gcc). GLIBC resultante
<= 2.34. Son las fuentes exactas de la v2.2 confirmada en RG40XX H/Knulli
(controles y sonido, 2026-12-26); la v2.2 final solo cambió docs/metadatos.
