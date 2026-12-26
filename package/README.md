# Kero Blaster v2.4 — PortMaster BYOF

La rana empleada de C&F Inc. llega a la RG: plataformas de acción y disparos de Pixel, creador de *Cave Story*, con el español de tu copia de Steam. Probado en hardware en RG40XX H con Knulli: controles y sonido confirmados en v2.2 e imagen entera sin recorte. En v2.2 y v2.3 Select+Start desactivaba los controles y había que salir por el menú del juego. En v2.4 el combo siguió igual, así que esta v2.4 nueva lo trae **desactivado por defecto**: Select+Start no hace nada y la salida es el menú in-game: Start → menú del juego → salir. ROCKNIX todavía sin probar.

No incluye el juego. Necesitas tu copia de Steam y descargar el depot macOS, porque dentro viene escondido el ejecutable Linux x86_64 que usa este port con box64 + WestonPack.

## Tus archivos (BYOF) — importante, `rsc_k` de macOS

En la consola de Steam (`Win+R`, `steam://open/console`) ejecuta:

```text
download_depot 292500 292502
```

Al terminar, en un PC Windows con Steam en la ruta habitual encontrarás:

```text
C:\Program Files (x86)\Steam\steamapps\content\app_292500\depot_292502\
```

Copia a `ports/keroblaster/gamedata/` de la consola:

- `KeroBlaster` y `libsteam_api.so`, de la raíz de `depot_292502`.
- La carpeta completa `rsc_k` de esta ruta exacta:

```text
C:\Program Files (x86)\Steam\steamapps\content\app_292500\depot_292502\KeroBlaster.app\Contents\Resources\rsc_k
```

Destino en la RG:

```text
ports/keroblaster/gamedata/rsc_k
```

Si Windows pregunta si reemplazar archivos, di que sí. No borres `rsc_k/profile/` si ya tenías partida o ajustes.

**No uses solo el `rsc_k` de Windows** del depot 292501: le faltan `img/button2.png` e `img/inputIcons.png`, y el juego sale tras la barra de carga. El `rsc_k` macOS es el completo. Si copias toda `KeroBlaster.app` dentro de `gamedata/`, el lanzador fusiona solo los archivos que falten sin pisar tu `profile/`.

## Instalación

- Zip completo: a **autoinstall**. No borra tu `gamedata/`, `conf/` ni partidas al reinstalar encima.
- Parche v2.4 anterior → v2.4 nueva (combo desactivado): se descomprime **encima de `ports/`**, nunca en autoinstall. Cambia lanzador, README y metadatos; no toca tu `gamedata/`.

## Controles (etiquetas físicas RG)

- Cruceta o stick izquierdo: mover y apuntar.
- **B**: salto / confirmar.
- **Y** o **A**: disparo.
- **X** o **R**: arma siguiente.
- **L**: arma anterior.
- **Start**: pausa / menú in-game. **Salir fiable: Start → menú del juego → salir.**
- **Select+Start: desactivado por defecto** en esta v2.4 nueva (dejaba los controles desactivados en RG). No hace nada; sal siempre por el menú in-game.

Los iconos de botones dentro del juego se ven como teclado: este ejecutable Linux solo lee teclado SDL y el mando se traduce con gptokeyb. Es normal en esta versión; los controles de arriba son los que funcionan.

## Imagen y sonido

El juego 480×320 se encaja entero en el panel 640×480 sin recorte, centrado a 640×427. El sonido va por ALSA real directo a hardware; si esa pasada cayera pronto en otra consola, el lanzador relanza sin sonido antes que dejarte sin juego.

Opciones creando archivos vacíos en `ports/keroblaster/conf/`:

- `stretch`: estira la imagen a todo el panel, deformando un poco.
- `no-sound`: fuerza el modo sin sonido.
- `no-alsa-wrapper`: ALSA directo sin el wrapper que fuerza escritura sin mmap.
- `gamepad-icons`: experimental, iconos de mando; en la RG probada dejó las teclas ignoradas, no recomendado.
- `combo-exit`: solo si lo creas vacío se reactiva el combo Select+Start de matar (experimental, no recomendado: desactivaba los controles). Por defecto viene desactivado y se sale por el menú in-game.

## Si falla

No relances a ciegas: copia `ports/keroblaster/log.txt` entero y di consola y firmware. El log dice si faltan datos macOS, qué pasada de audio entró y dónde salió el juego.

## Créditos y enlaces

- Juego: Studio Pixel / Playism — https://store.steampowered.com/app/292500/?l=spanish&snr=1_5_9__413
- box64: https://github.com/ptitSeb/box64
- WestonPack: https://github.com/binarycounter/Westonpack/wiki/

Kero Blaster y sus datos son de sus autores; este paquete no incluye el juego ni sus archivos.
