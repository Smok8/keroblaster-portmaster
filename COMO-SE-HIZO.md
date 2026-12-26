# Kero Blaster — cómo se hizo v1 experimental
- Binario del depot desde depot 292502 raíz: ELF 64-bit x86-64 GNU/Linux, stripped, 1.595.776 B, BuildID ee707c3a...
- DT_NEEDED: libSDL2-2.0.so.0, libsteam_api.so, libstdc++.so.6 (GLIBCXX máx 3.4.19), libc GLIBC máx 2.29, RUNPATH ${ORIGIN}.
- Símbolos SDL: solo ventana/renderer/texturas/eventos; sin joystick/audio SDL. Audio dlopen ALSA/Pulse/JACK. Input probable teclado -> gptokeyb.
- Ruta: box64 + WestonPack crusty_glx_gl4es reutilizada de YHTWTG/Dr Atominus, reintento SDL emulado x11 si primera pasada cae.
- BYOF: KeroBlaster + libsteam_api.so + rsc_k en ports/keroblaster/gamedata/. Lanzador rescata rsc_k de KeroBlaster.app/Contents/Resources si se copió depot entero.
- Zip jugable sin binario/datos del juego, sin COMO-SE-HIZO. Sin probar en RG.
- Pink Hour: añadido gratis a biblioteca; después de Kero, repetir download_depot 409670 409671/409672 e inspeccionar si trae ELF igual.

## v1.3 (log RG 2026-12-25)

Arranque v1: ventana/renderer opengles2 OK, muerte exit 16 por SDL_RenderCopyF ausente en SDL envuelto box64. Shim x86_64 libkero-shim.so precargado LD_PRELOAD: RenderCopyF->RenderCopy redondeando, SetTextureScaleMode no-op, GetDisplayUsableBounds->GetDisplayBounds, OpenURL no-op. Cover nueva; port.json items incluye cover.png/screenshot.png raiz (v1 no salia en autoinstall porque items solo traia script y carpeta).

## v1.3 (2026-12-25, log RG)
- Barra de carga completa y crash 139 justo tras `dlclose(libpulse.so.0)`: miniaudio prueba PulseAudio primero, el libpulse envuelto de box64/Knulli no expone `pa_threaded_mainloop_set_name` y cae al descargar. Arreglo: `shim/libpulse.so.0` falso x86_64 (61 simbolos pa_* devolviendo NULL, fuente `fake-libpulse.c`) forzado con `BOX64_EMULATED_LIBS=libpulse.so.0` y shim primero en `BOX64_LD_LIBRARY_PATH`; el backend Pulse falla limpio y miniaudio pasa a ALSA.
- Reintento si cae: sin dynarec (antes SDL emulado, que salia 0 sin dibujar).
- Autoinstall sin entrada gamelist/cover: `port.json` y `gameinfo.xml` estaban dentro de `keroblaster/`; van en la raiz del zip, gameinfo con `<gameList><game>` e imagen `./keroblaster/cover.png`, port.json version 4 items script+carpeta (patron CTR v1.5).

- v1.3: ALSA hw:0,0 sin dmix (IPC semaphore crasheaba al dlclose, log RG 25-12); reserva libasound falso sin sonido. Cover patron CTR: raiz cover/screenshot/gameinfo/port.json/README, rtr true, imagen ./keroblaster/cover.png. Si gamelist vieja sin cover persiste, borrar entrada Kero en ES y reinstalar autoinstall.

## v1.4 (log RG 2026-12-25, log-48c278e8)
- Pasada 1: `Unknown PCM hw:0,0/dmix/hw` — nuestro `ALSA_CONFIG_PATH` sustituia la config del sistema y sin alsa.conf no existen los tipos hw/plug/dmix. Arreglo: generar asound-hw.conf incluyendo `</usr/share/alsa/alsa.conf>` si existe, luego pcm.!default plug->hw:0,0.
- Pasada 2: libasound falso que devolvia -1 en todo tampoco servia: miniaudio rechazaba ALSA y tras JACK ausente el juego segfault 139 igual que sin backend. Arreglo: libasound nulo FUNCIONAL (fake-libasound.c): abre PCM dummy, hw/sw params plausibles, sin mmap (RW_INTERLEAVED), writei consume al ritmo de muestreo, poll listo, hints default. Si ALSA real falla, arranca sin sonido en vez de caer.
- Cover: paquete v1.3 correcto en hardware (entrada hecha a mano); sin cambios de cover en v1.4.

## v1.5 (log RG 2026-12-25, log-97b2a7ae)
- Auditoria dependencias: DT_NEEDED SDL2/pthread/dl/m/libc envueltas box64, libsteam_api BYOF emulada, libstdc++/libgcc_s x86_64 incluidas. dlopen: libpulse/libasound/libjack/steamclient. Los "missing" libgbm/libGL son fallback WestonPack, steamclient esperado sin Steam, libpulse.so/libjack.so son sondeo miniaudio.
- Fallo real pasada 1: ALSA `Unexpected char` en asound-hw.conf v1.4 (include dentro del archivo) -> ALSA rechazado -> JACK ausente -> segfault 139. v1.5: ALSA_CONFIG_PATH lista `sistema:override`, override expandido sin `hw:0,0` entrecomillado; parse verificado en host con libasound.
- LD_PRELOAD x86_64 contaminaba procesos aarch64 Weston (errores cannot preload). v1.5 BOX64_LD_PRELOAD, solo binario emulado.
- Pasada 2 fake ALSA dlclose y salida silenciosa: fake con log hint/open/close para diagnosticar si se repite.

## v1.6 (2026-12-25, log instalacion limpia)
- Log v1.5: config ALSA ya parseaba; miniaudio enumeraba dmix/dsnoop y
  pcm_direct no crea semaforo IPC en Knulli (9 avisos), dlclose libasound y
  box64 disfrazo el segfault como exit 0 ("Sigfault while quitting"), asi que
  la pasada 2 nunca entraba. Cerca en datos/graficos; muro solo audio.
- Arreglo: overrides pcm.!default/dmix/dsnoop/sysdefault a plug hw:0,0;
  reintento si exit!=0 O sesion <12 s; pasada 2 libasound nulo con mmap
  aceptado + log fflush (probado en host); pasada 3 ALSA real PCM null.
- Sin probar en RG. Post NO PUBLICAR.

## v1.7 (log RG 25-12, verificado en host)
- Pasada 1 caia con `Unknown PCM dmix:0` / `dmix:0,0`: miniaudio en modo
  compartido abre dmix con parametros y nuestro override `pcm.!dmix` sin
  @args rechazaba el parametro. Reproducido en host x86_64 con libasound real
  y harness propio (dlopen+snd_pcm_open): config vieja -22 en dmix:0,
  dmix:0,0, dsnoop:0, sysdefault:0.
- Arreglo: `@args [ CARD DEV ]` en dmix/dsnoop y `@args [ CARD ]` en
  sysdefault, en config hw y null. Verificado en host abriendo default,
  dmix:0, dmix:0,0, dsnoop:0, dsnoop:0,0 y sysdefault:0 (slave null en host,
  hw:0,0 en RG).
- Pasada 2 fake: IOID neutro (NULL) y log en prepare/start/sw_params.
- Host sin datos del juego: el ELF se para antes con dialogo de error
  (SDL_ShowSimpleMessageBox/zenity), no llega a audio; la verificacion host
  es de la config ALSA y del fake, no del juego completo.

## v1.8 (2026-12-25, log RG v1.7)
Pasada real: dlclose(libasound) + segfault 139 sin Unknown PCM ni apertura
visible. Pasada falsa: open/hw/sw/prepare, hint/open/close x2, dlclose +
segfault disfrazado exit 0. Patron comun v1.1-v1.7: crash justo al descargar
el backend de audio bajo box64. Arreglo: shim x86_64 ignora dlclose (fuga
segura en proceso de juego) y ALSA falso funcional primero, real segundo,
null tercero. Verificado en host: harness dlopen fake ALSA open/hw/sw/
prepare/start/writei/hint/close/dlclose con ASan, solo leaks del harness;
ELF completo en host sin datos no llega a audio, no prueba RG.

## APARCADO 2026-12-25 noche (log RG v1.8 log-a3544099)
3 pasadas idénticas, 6 s, exit 0 disfrazado, "Sigfault while quitting".
Fake ALSA: open/hw/sw/prepare/hint, nunca start/writei. Real/null: sin
apertura visible. Shim interceptó dlclose Pulse pero no los dlclose finales
(box64 "Call to dlclose" sin shim): sospecha ruta de QUIT tras fallo
ma_device_init, dlclose síntoma no causa. Dejar para mañana fresco.
Nota completa y plan: ESTADO-APARCADO-2026-12-25.md. Post NO PUBLICAR.

## v1.9 diagnostica (2026-12-26, retomado fresco)
- Relectura log v1.8: el juego NO imprime "Audio device open/start failed"
  (strings del ELF; funcion audio 0x409fc0: ma_device_init 44100Hz y
  ma_device_start, imprime y devuelve 0 si fallan). Ausencia = init/start
  pudieron tener exito. El fake v1.8 no registraba writei/avail/poll/mmap/
  state, asi que el hilo de audio pudo escribir en silencio. Los dlclose
  finales de box64 + "Sigfault while quitting" pueden ser limpieza al salir,
  no causa. Las 3 pasadas identicas encajan con salida por otra via.
- Host: ELF nativo Xvfb software sin datos: font kerofont.png falta ->
  SDL_ShowSimpleMessageBox "Error: Initialize Game." y _exit(0). El juego
  escribe rsc_k/debuglog/YYYYMMDD.dbg y lee rsc_k/profile/*.bin.
- v1.9 UNA sola pasada: fake ALSA log completo con timestamps/args/retorno
  (repetitivas contadas), shim con exit/_exit/abort/SDL_Quit, SDL_PollEvent
  QUIT/WINDOW, RenderPresent contado, fopen/open/openat fallidos fuera de
  rutas sistema, pthread_create, dlclose ignorado. Lanzador vuelca
  rsc_k/debuglog/*.dbg y lista profile al final.
- Verificado host: harness dlopen fake ASan secuencia miniaudio OK
  (open/hw/sw/prepare/start/poll/avail/writei/hint/close); ELF Xvfb con
  shim diagnostico registra fopen fallidos exactos, messagebox y _exit.
  Host no prueba RG/box64/Mali. Post NO PUBLICAR.

## v2.0 (2026-12-26, log RG v1.9 log-7a402f7a)
- Diagnostica cumplio: audio fake FUNCIONA (pcm#1 44100Hz estereo fmt2,
  buffer1323 periodos3, prepare, hilo audio, poll POLLOUT + writei 441
  frames cada ~10ms, 30 registradas). Sin QUIT, solo WINDOW; ~90 presents
  barra. Salida a +3404ms: fopen FALLO rsc_k/img/button2.png y
  localize/en.lproj/button2.png -> SDL_ShowSimpleMessageBox
  "load tex: button2". dlclose finales/Sigfault while quitting = limpieza.
- Causa: rsc_k Windows (depot 292501, 1109 archivos) es subconjunto del
  macOS (292502 app Resources, 1119): solo macOS trae img/button2.png,
  img/inputIcons.png y assist/ (listado kero-listado.csv).
  Nuestra guia decia "rsc_k de cualquiera" — error nuestro.
- v2.0: lanzador fusiona rsc_k macOS solo-faltantes si KeroBlaster.app esta
  en gamedata (cp -rn, conserva profile), preflight button2/inputIcons con
  mensaje exacto si faltan. Fake ALSA quiet (KERO_FAKE_ALSA_QUIET) y
  BOX64_LOG=0 por defecto (conf/box64-log para activar). Sigue sin sonido:
  primero confirmar arranque/juego/mando/espanol, sonido real despues.
- Host: fake quiet dlopen open/writei441/close OK; simulacion fusion
  conserva profile y anade button2/inputIcons. RG aun sin confirmar v2.0.

## v2.1 (2026-12-26, RG v2.0 arranco sin sonido/recortada/teclado, sin salir)
- Log v1.9 + desensamblado ELF: juego 480x320, ventana screensize*480x320,
  fullscreen desktop, mag/center (80,80). scaling_mode!=1: blit final
  720x480 en x=-40 sobre 640x480 (fill 3:2) = recorte lateral que vio
  Smok. scaling_mode=1 estira a 640x480 deformando.
- Shim v2.1: CreateWindow/SetWindowSize/Position forzados al panel
  (KERO_PANEL_W/H), SetWindowFullscreen ignorado, GetDesktopDisplayMode y
  usable bounds al panel, RenderCopyF encaja destinos grandes que se salen
  preservando aspecto centrado (720x480->640x427 en (0,26), verificado en
  host con harness; sprite normal intacto). Log de teclas scancode (20),
  present cada 600. GLIBC max 2.34 (sin atoi: __isoc23_strtol daba 2.38).
- Controles: ELF sin joystick SDL, solo teclado scancodes. Defecto juego
  flechas/Z salto/X disparo/A-S arma/Esc pausa (keyconfig 14 bytes).
  interface_mode int32 profile: 0 teclado, 1 mando, 2 asistido; lanzador
  siembra 1 (conf/keyboard-icons revierte) y scaling_mode=0 (conf/stretch
  estira). gptk con [config]/[controls], back/start, etiquetas fisicas:
  B salto, Y/A disparo, X/R arma siguiente, L anterior, Start pausa.
- Select+Start no salia: gptk sin cabeceras ni back, y gptokeyb heredaba
  mapping a/b x/y intercambiado. Ahora gptokeyb con entorno limpio
  (sin LD_PRELOAD, mapping original) y pid en log.
- Audio una variable: pasada 1 ALSA real hw (EMU solo fake pulse, fake
  ALSA movido a shim/fake/ y lanzador borra el de v2.0 que el parche no
  puede borrar), fallback fake sin sonido si exit!=0 o <12s sin 600
  presents. conf/no-sound, conf/real-audio-only.
- Sin confirmar aun en RG: sonido real, iconos, combo salida.

## v2.2 (2026-12-26, log RG v2.1 log-50f9508e)
- v2.1 RG: blit encajado 640x427 en (0,26) OK, titulo cargado, sesion 29 s
  Terminated (Select+Start salio). Pero ninguna tecla funcionaba y sin
  sonido. Log: gptokeyb UINPUT OK, KEYDOWN scancodes correctos en SDL
  (80/82/79/81 flechas, 29 Z, 27 X, 4 A, 22 S = mapeo por defecto del ELF
  verificado en desensamblado), el juego los ignoraba. Unico cambio de
  input vs v2.0 jugable: interface_mode=1 sembrado por el lanzador.
  El ELF no tiene simbolos joystick/gamecontroller SDL, solo teclado:
  modo mando = sordo. v2.2 siembra interface_mode=0 (iconos de teclado,
  jugable primero); conf/gamepad-icons experimental revierte a 1.
- Audio v2.1: pasada ALSA real hw, dlopen libasound envuelto, hilo audio
  creado, titulo OK, cero errores ALSA/miniaudio en 29 s, pero mudo.
  Sospecha mmap bajo box64 (leccion Momodora/Dr. Atominus: mmap=false).
  v2.2 wrapper x86_64 shim/real/libasound.so.2 (fuente real-libasound.c,
  66 simbolos snd_*): reenvia al libasound del firmware por ruta absoluta
  (/usr/lib64 etc., KERO_REAL_ALSA override) forzando
  snd_pcm_hw_params_set_access a RW_INTERLEAVED (3) y registrando
  open/set_access/writei frames+retorno+pico int16. Verificado en host
  contra ALSA null: open/any/set_access 0->3/get_access=3/hw_params/
  prepare/writei 441 pico 1000/close OK. GLIBC max 2.34.
  conf/no-alsa-wrapper = directo como v2.1. Lanzador registra aplay -l y
  amixer Master/PCM si existen. Fallback fake sin sonido si cae pronto.
- Log legible: BOX64_DLSYM_ERROR=0 salvo conf/box64-log (v2.1: 22941
  lineas de spam dlsym). Shim registra KEYUP y WINDOWEVENT ademas de
  KEYDOWN (40/10 primeras).
- Sin confirmar aun en RG: teclas con interface_mode=0 en esta version,
  sonido real con wrapper RW.

## v2.2 final publicable (2026-12-26, confirmación en RG40XX H)
- Confirmado en hardware: en RG40XX H/Knulli la v2.2: controles funcionan y hay
  sonido. Imagen entera sin recorte y Select+Start ya confirmados en v2.1
  (blit 640x427 en (0,26), sesión Terminated a los 29 s). Español presente
  en el rsc_k macOS (localize/es.lproj). ROCKNIX sin probar.
- Cierre final SIN tocar código: mismo lanzador, gptk, shims (.so y fuente),
  box64, librerías y cover Steam que la v2.2 probada; solo cambian README
  (raíz y keroblaster/), port.json y gameinfo.xml (fuera NO PUBLICAR/
  experimental, dentro estado probado y ruta BYOF completa). Verificado por
  diff de hashes stage-v22 vs stage-v22-final: 4 archivos de docs/metadatos.
- Completa ligera comprimida a autoinstall: keroblaster-v2.2-final.zip,
  6.217.775 B, SHA-256
  1612a1649429b55254c9f6f399e17b5acdd731a036f429bd34ffa77baf24e41b.
  Parche solo docs v2.2 -> v2.2 final encima de ports/ (nunca autoinstall):
  keroblaster-v2.2-a-v2.2-final-parche-docs.zip, SHA-256
  d014ad1d92b16f205606a47f243b9464e792f75d4c8fc5c1ee1126128bd72db9.
- Cover: cápsula oficial Steam app 292500 entera sin recorte en 640x480
  (fondo desenfocado del mismo arte), SHA-256
  519b983c6f8d1e0a0cfc18e8a68cb18993d05ab51bb9e3ffc21e99bbb4ca27db,
  idéntica en raíz, keroblaster/, screenshot y portada de publicar.
  gameinfo.xml imagen ./keroblaster/cover.png, port.json version 4 fijo,
  exp:false, items KeroBlaster.sh + keroblaster.
- Zip jugable sin COMO-SE-HIZO, sin binario ni datos del juego
  (gamedata solo .keep), cero symlinks, ejecutables con permiso en el zip,
  unzip -t y bash -n OK. Post SE PUEDE PUBLICAR y GUIA-GAMEDATA.md fuera
  del zip; COMO-SE-HIZO solo en el pack git, con shims en fuente.
- Limitaciones honestas: iconos internos de teclado (interface_mode=0, el
  ELF solo lee teclado SDL), ROCKNIX sin probar, BYOF depot macOS 292502
  con rsc_k completo obligatorio.

## v2.3 salida Select+Start (2026-12-26, pendiente confirmación RG)
- Ya con controles y sonido en v2.2, reportó que al pulsar
  Select+Start los controles se quedaban pillados y tenía que salir por
  el menú in-game. La afirmación anterior de salida limpia venía de la
  sesión v2.1 terminada (Terminated), no de un combo confirmado limpio
  en v2.2; queda corregido aquí y en el post (NO PUBLICAR v2.3 hasta
  que se confirme la salida).
- Causa probable doble, por código: (1) el .gptk mapeaba back y start
  a Esc, así que el combo abría pausa y la tecla Esc podía quedar
  pillada en el uinput de gptokeyb; (2) el kill de gptokeyb busca el
  proceso "box64", pero box64 corre bajo westonwrap/sudo y ese kill no
  siempre lo alcanza; si gptokeyb muere tras el combo y el juego sigue
  vivo, nadie traduce el mando y todo queda pillado hasta salir por
  menú. Además el lanzador nunca cerraba gptokeyb al terminar, y una
  salida por combo en <12 s podía disparar el fallback de audio.
- Arreglo v2.3, solo lanzador + .gptk (shims, box64, cover y audio byte
  a byte como v2.2 final; diff stage-v22-final vs stage-v23 = 6
  archivos: KeroBlaster.sh, keroblaster.gptk, README x2, port.json,
  gameinfo.xml):
  - .gptk: back y guide sin tecla (el combo lo detecta gptokeyb por
    botón, no por tecla); start sigue Esc = pausa.
  - Lanzador vigila el juego en segundo plano: si gptokeyb muere con el
    juego vivo, marca EXIT_VIA_COMBO, mata box64/runner (TERM y luego
    KILL, con sudo si hace falta) y no relanza el fallback de audio.
    Comprobación de vida por /proc/<pid>, no kill -0, porque el juego
    puede correr como root vía sudo/westonwrap y kill -0 daría EPERM.
  - Al terminar (menú o combo) el lanzador cierra gptokeyb con TERM/KILL
    para soltar las teclas uinput antes de westonwrap cleanup/pm_finish.
- Verificado en host: bash -n OK; simulación del vigilante con procesos
  falsos (gptokeyb muere a los 2 s, box64 falso muere, wait=143,
  combo=1, sin box64 vivo); simulación parche v2.2 final -> v2.3 y
  rollback sobre extracción, diff exacto contra stage-v23/v22-final;
  unzip -t OK en los tres zips, ejecutables 755 dentro, sin
  COMO-SE-HIZO ni datos del juego, gamedata solo .keep.
- Entregables: completa ligera a autoinstall keroblaster-v2.3.zip
  6.260.568 B SHA-256
  a14c14b0b833eafc7b23af0de924fb0cfd0e511f9d8ee9ac97687afaeddb0466;
  parche v2.2 final -> v2.3 encima de ports/
  keroblaster-v2.2-final-a-v2.3-parche.zip SHA-256
  0c4cea2c50811064059e778f091d9d9c9493882240b0ca15b00d0bac94724311;
  rollback v2.3 -> v2.2 final encima de ports/
  keroblaster-v2.3-a-v2.2-final-rollback.zip SHA-256
  bb8f81a092ccffcebfded4b22985ce17e7b360b00bbe02d43b7dbb7eb44253b7.
- Honesto: salida v2.3 sin confirmar en RG; controles/sonido/imagen
  son los de v2.2 probada y no se han tocado. Si el combo sigue sin
  salir, log.txt entero: debe llevar "gptokeyb murio con el juego vivo"
  y "salida_por_combo=1" si el vigilante entró.


## v2.4 — salida Select+Start por PID exacto (26-12-2026)

confirmado en hardware: en RG que v2.3 seguía desactivando los controles con
Select+Start, igual que v2.2, y que la salida fiable es el menú in-game.
Diagnóstico: el combo mata gptokeyb (westonwrap lo usa como señal de
kill, visible en el log v2.1), pero el kill del juego por nombre
(`killall box64` de gptokeyb y `pkill -x box64` del vigilante v2.3) no
alcanza al box64 bajo westonwrap/sudo en su Knulli — comm distinto del
invitado o pkill ausente en el firmware — y el juego queda vivo sin
traductor de mando. v2.4: el runner registra `.runner.pid` y
`.box64.pid`, el vigilante detecta la muerte de gptokeyb (incluido
estado zombie) y mata por PID exacto con sudo, respaldo killall por
nombre, log de procesos antes/después. `conf/menu-exit-only` lanza
gptokeyb sin `-1 <app>` y desactiva el combo; salida solo por menú
in-game (Start → salir), documentada como vía fiable en README y post.
Simulación host: gptokeyb falso muere, vigilante detecta, kill por PID
exacto, wait=143, juego muerto. Sin confirmar aún en RG.


## v2.4 nueva — Select+Start desactivado por defecto (26-12-2026)

confirmado en hardware: que en la v2.4 anterior el combo seguía desactivando
los controles igual que en v2.2/v2.3, y pidió una nueva 2.4 con eso
desactivado y salida por el menú in-game. Mismo número de versión,
archivo nuevo para evitar caché: `keroblaster-v2.4-menu.zip`.

Cambio único de código, en el lanzador: se invierte el defecto. Antes
el combo de matar de gptokeyb (`$GPTOKEYB "box64"`, con `-1`) iba
activo salvo que existiera `conf/menu-exit-only`. Ahora gptokeyb se
lanza siempre sin el `-1 <app>` (solo el binario), así Select+Start
no mata gptokeyb ni deja el juego vivo sin traductor de mando; se sale
por el menú in-game (Start → menú del juego → salir), vía confirmada.
Solo si existe `conf/combo-exit` se reactiva el combo (experimental,
no recomendado). El paquete incluye además el marcador vacío
`keroblaster/conf/menu-exit-only` como señal visible, aunque el
defecto ya no depende de él. Shims, box64, librerías, cover, audio y
`.gptk` byte a byte como la v2.4 anterior; diff de stage = lanzador,
README x2, `port.json`, `gameinfo.xml` y el marcador.

Verificado en host: `bash -n`, simulación de la selección gptokeyb
(sin `conf/combo-exit` → binario sin `-1`; con él → combo), parche
simulado sobre la v2.4 anterior con diff exacto contra el stage nuevo,
`unzip -t` en completa/parche/rollback, ejecutables con permiso dentro
del zip, cero symlinks, sin COMO-SE-HIZO ni datos del juego dentro.
Pendiente de confirmar en RG que Select+Start ya no desactiva nada y
que la salida por menú sigue limpia; el juego en sí es el ya probado.
