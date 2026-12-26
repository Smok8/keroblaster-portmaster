# Kero Blaster v2.4 — build y empaquetado

Port wrapper BYOF: no se compila el juego. El ejecutable Linux x86_64 y los
datos salen de la copia Steam del usuario (depot macOS 292502); lo nuestro es
el lanzador, el mapeo gptokeyb y cuatro shims x86_64 con fuente.

## Shims (fuente en `parches-codigo/` y `stub/`, script `build-shims.sh`)

Compilar en host x86_64 (o cross x86_64) con gcc, GLIBC resultante <= 2.34:

```sh
gcc -shared -fPIC -O2 -o libkero-shim.so kero-shim.c -ldl
gcc -shared -fPIC -O2 -Wl,-soname,libpulse.so.0 -o libpulse.so.0 fake-libpulse.c
gcc -shared -fPIC -O2 -o fake/libasound.so.2 fake-libasound.c
gcc -shared -fPIC -O2 -o real/libasound.so.2 real-libasound.c -ldl
```

- `kero-shim.c` -> `keroblaster/shim/libkero-shim.so`: símbolos SDL que el
  SDL envuelto de box64 no expone (RenderCopyF), ventana al panel, blit
  final encajado sin recorte, dlclose ignorado, diagnóstico de salida.
- `fake-libpulse.c` -> `keroblaster/shim/libpulse.so.0`: Pulse falso que
  falla limpio para que miniaudio pase a ALSA.
- `fake-libasound.c` -> `keroblaster/shim/fake/libasound.so.2`: ALSA nulo
  funcional sin sonido, red de seguridad si la pasada real cae pronto.
- `real-libasound.c` -> `keroblaster/shim/real/libasound.so.2`: wrapper que
  reenvía al libasound del firmware forzando RW_INTERLEAVED sin mmap
  (esto devolvió el sonido en RG) y registra open/set_access/writei.

## Paquete jugable

Layout autoinstall: `KeroBlaster.sh`, `README.md`, `cover.png`,
`screenshot.png`, `gameinfo.xml` y `port.json` en raíz; carpeta
`keroblaster/` con cover/screenshot, README, gptk, box64 + libstdc++/libgcc_s
x86_64, licencias, shims (.so y fuente .c) y marcadores `.keep` en
`conf/`, `gamedata/` y `savedata/`. `port.json` con `"version": 4` fijo y
`"exp": false`; `gameinfo.xml` con imagen `./keroblaster/cover.png`.
Sin COMO-SE-HIZO, sin binario ni datos del juego, cero symlinks, zip
comprimido (deflate) y ejecutables con permiso dentro del zip.

La v2.2 final es la v2.2 probada en RG40XX H/Knulli (controles y sonido
confirmados en hardware el 2026-12-26) con solo README y metadatos
actualizados a publicable; código idéntico verificado por hashes.

- Completa a autoinstall: `keroblaster-v2.2-final.zip`, SHA-256
  `1612a1649429b55254c9f6f399e17b5acdd731a036f429bd34ffa77baf24e41b`
- Parche solo docs encima de `ports/`: SHA-256
  `d014ad1d92b16f205606a47f243b9464e792f75d4c8fc5c1ee1126128bd72db9`

## BYOF

`download_depot 292500 292502` en la consola de Steam. A
`ports/keroblaster/gamedata/`: `KeroBlaster` y `libsteam_api.so` de la raíz
de `depot_292502` y la carpeta `rsc_k` completa de
`KeroBlaster.app/Contents/Resources/`. El `rsc_k` de Windows (292501) viene
incompleto y no sirve solo. Detalle en `GUIA-GAMEDATA.md`.

## v2.3 salida Select+Start (vigilante)

Solo lanzador + .gptk: back/guide sin tecla en el .gptk y vigilante en
el lanzador que, si gptokeyb muere con el juego vivo, mata box64/runner
y cierra gptokeyb para soltar teclas. Shims sin cambios. Pendiente de
confirmar en RG; detalle en COMO-SE-HIZO.md.

## v2.4 salida por PID exacto y v2.4 nueva combo desactivado por defecto

Solo lanzador + README/metadatos, shims sin recompilar. Runner con PID
exacto, vigilante con detección zombie y kill por PID. V2.4 nueva (mismo numero, keroblaster-v2.4-menu.zip): combo Select+Start desactivado por defecto, salida por menu in-game.
Zip completo comprimido a autoinstall (keroblaster-v2.4-menu.zip), parche
v2.4 anterior->v2.4 nueva encima de ports/, rollback a la v2.4 anterior. Verificado host: bash -n, simulación watcher/kill exacto,
unzip -t, parche/rollback sobre extracción.

Salida: Start -> menu in-game -> salir. Select+Start desactivado por defecto en la v2.4 nueva (keroblaster-v2.4-menu.zip); solo conf/combo-exit lo reactiva (experimental).
