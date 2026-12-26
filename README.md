# 🐸🔫 Kero Blaster v2.4 para PortMaster (BYOF)

La rana empleada de C&F Inc. ya limpia teletransportadores en la pequeña: plataformas de acción y disparos de **Pixel, creador de Cave Story**, en **español** con tu copia de Steam. Jefes, armas que se van desbloqueando y ese pixel art tan suyo, ahora en el bolsillo. ✨

| Portada | En juego | En juego |
| :---: | :---: | :---: |
| [![Portada](screenshots/cover.png)](screenshots/cover.png) | [![En juego](screenshots/screenshot-1.png)](screenshots/screenshot-1.png) | [![En juego](screenshots/screenshot-2.png)](screenshots/screenshot-2.png) |

*Capturas in-game de la ficha oficial de Steam; la portada es arte del port. En la consola el juego 480×320 se encaja entero en el panel 640×480, centrado y sin recorte.*

## 📥 Descarga

**[⬇️ Descargar keroblaster-v2.4-menu.zip](https://github.com/Smok8/keroblaster-portmaster/releases/download/v2.4/keroblaster-v2.4-menu.zip)** — release v2.4 normal y visible, con la guía de gamedata como asset extra.

MD5: `66743f1179ec1ca0eaae36f2f8dda23a` · SHA-256: `1487864efe8a6209252d6a168c38e970878b14c5883042d4e03a18cf75110e80` · Tamaño: 6261932 bytes

## ✨ Qué trae

- ✅ Probado en **RG40XX H / Knulli**: controles, sonido e imagen entera sin recorte
- 🚪 **Para salir: Start → menú del juego → salir** (Select+Start desactivado por defecto en v2.4: desactivaba los controles)
- 🖼️ Imagen 480×320 encajada entera en 640×480, centrada
- ⌨️ Los iconos internos salen como teclado; el mando se traduce por detrás y los controles de abajo son los que funcionan

## 📥 Instalación (BYOF, tu copia de Steam)

No se incluye el juego: necesitas tu copia. Guía completa en [GUIA-GAMEDATA.md](GUIA-GAMEDATA.md).

1. Copia el zip a `ports/autoinstall` de la SD, abre PortMaster y se instala solo.
2. En la consola de Steam: `download_depot 292500 292502`
3. Copia a `ports/keroblaster/gamedata/` el `KeroBlaster` y el `libsteam_api.so` de la raíz de `depot_292502`, y la carpeta `rsc_k` completa de `KeroBlaster.app\Contents\Resources\rsc_k`. No uses solo el `rsc_k` de Windows: le faltan dos imágenes y sale tras la carga.

## 🎮 Controles

- **Cruceta/stick:** mover y apuntar
- **B:** salto · **Y/A:** disparo
- **X/R:** arma siguiente · **L:** arma anterior
- **Start:** pausa/menú (salir desde ahí)

## 🔧 Cómo se ha hecho

Todo el proceso, versión a versión, en [COMO-SE-HIZO.md](COMO-SE-HIZO.md): el ELF Linux x86_64 escondido en el depot macOS, box64 + WestonPack, el shim que encaja la imagen sin recorte y el de audio ALSA sin mmap que desmutó el juego, y por qué el `rsc_k` de Windows incompleto era la causa de los primeros fallos. Compilación en [BUILD.md](BUILD.md), shims completos en `parches-codigo/` y `stub/`, paquete sin binarios del juego ni datos en `package/`.

⚠️ ROCKNIX sin probar todavía. Si algo falla, pasa `ports/keroblaster/log.txt` entero con consola y firmware, sin relanzar a ciegas.
