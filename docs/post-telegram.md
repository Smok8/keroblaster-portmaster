# ✅ SE PUEDE PUBLICAR — Kero Blaster v2.4 🐸

🐸🔫 **Kero Blaster v2.4 para RG H700** 🔫🐸

La rana empleada de C&F Inc. ya limpia teletransportadores en la pequeña: plataformas de acción y disparos de **Pixel, creador de Cave Story**, en **español** con tu copia de Steam. Jefes, armas que se van desbloqueando y ese pixel art tan suyo, ahora en el bolsillo. ✨

✅ Probado en **RG40XX H / Knulli**: controles, sonido e imagen entera sin recorte. 🚪 **Para salir: Start → menú del juego → salir.** Select+Start viene **desactivado por defecto** en esta v2.4 (desactivaba los controles en RG): no hace nada, la salida es por el menú in-game.
🎮 Cruceta/stick mover y apuntar · **B** salto · **Y/A** disparo · **X/R** arma siguiente · **L** arma anterior · **Start** pausa/menú (salir desde ahí).
🖼️ Juego 480×320 encajado entero en el panel 640×480, centrado y sin comerse los lados.
⌨️ Los iconos de botones dentro del juego salen como teclado: este ejecutable solo lee teclado y el mando se traduce por detrás. Los controles de arriba son los que funcionan.
⚠️ **ROCKNIX sin probar todavía.** Si lo pruebas ahí, log y firmware ayudan mucho.

🛠️ **La técnica, en corto:** Steam solo anuncia Windows y macOS, pero en la raíz del depot macOS viene escondido un ejecutable **Linux x86_64**. El port lo corre con **box64 + WestonPack** y shims propios: uno encaja la imagen sin recorte y otro hace que el audio ALSA escriba sin mmap, que era lo que dejaba el juego mudo. La causa de los primeros fallos no era el audio, era que el `rsc_k` de Windows viene incompleto; con el de macOS arranca.

📦 **Instalación:** zip completo a **autoinstall**. No incluye el juego: es **BYOF** con tu copia de Steam.

1. En la consola de Steam (`Win+R` → `steam://open/console`):
   `download_depot 292500 292502`
2. Copia a `ports/keroblaster/gamedata/` el `KeroBlaster` y el `libsteam_api.so` sueltos de la raíz de `depot_292502`.
3. Copia también la carpeta `rsc_k` completa de esta ruta:
   `C:\Program Files (x86)\Steam\steamapps\content\app_292500\depot_292502\KeroBlaster.app\Contents\Resources\rsc_k`
   Destino: `ports/keroblaster/gamedata/rsc_k`. Si pregunta reemplazar, sí; no borres `rsc_k/profile/` si ya tenías partida.

🚫 No uses solo el `rsc_k` de Windows: le faltan dos imágenes y el juego sale tras la barra de carga. El bueno es el de macOS, como arriba.

🔗 **Enlaces:**
- Juego (Studio Pixel / Playism): https://store.steampowered.com/app/292500/?l=spanish&snr=1_5_9__413
- box64: https://github.com/ptitSeb/box64
- WestonPack: https://github.com/binarycounter/Westonpack/wiki/

📁 `keroblaster-v2.4-menu.zip` — SHA-256 `9db87f34c04ba3c0a57d89b61194584f0ebb1767cd9406fa58dc6d56c538c8ba`

Quien ya tenga la v2.4 anterior puede aplicar el parche pequeño v2.4 → v2.4 nueva encima de `ports/` (nunca en autoinstall), sin tocar sus datos: solo desactiva el combo Select+Start por defecto.

Si algo falla, no relances a ciegas: pasa `ports/keroblaster/log.txt` entero con consola y firmware. 🐁
