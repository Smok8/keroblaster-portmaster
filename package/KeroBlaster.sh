# Kero Blaster v2.4 BYOF: ELF Linux x86_64 del depot 292502, SDL2 renderer, box64+WestonPack. v2.2 controles y sonido confirmados en RG; Select+Start desactivaba los controles en v2.2-v2.4, asi que en esta v2.4 (nueva) el combo viene DESACTIVADO por defecto.
# Teclado via gptokeyb (sin simbolos joystick SDL); salir por menu in-game: Start -> menu del juego -> salir.
XDG_DATA_HOME=${XDG_DATA_HOME:-$HOME/.local/share}
if [ -d "/opt/system/Tools/PortMaster/" ]; then controlfolder="/opt/system/Tools/PortMaster"
elif [ -d "/opt/tools/PortMaster/" ]; then controlfolder="/opt/tools/PortMaster"
elif [ -d "$XDG_DATA_HOME/PortMaster/" ]; then controlfolder="$XDG_DATA_HOME/PortMaster"
else controlfolder="/roms/ports/PortMaster"; fi
source $controlfolder/control.txt
[ -f "${controlfolder}/mod_${CFW_NAME}.txt" ] && source "${controlfolder}/mod_${CFW_NAME}.txt"
get_controls
GAMEDIR=/$directory/ports/keroblaster
CONFDIR="$GAMEDIR/conf"
mkdir -p "$CONFDIR" "$GAMEDIR/gamedata" "$GAMEDIR/savedata"
cd "$GAMEDIR"
> "$GAMEDIR/log.txt" && exec > >(tee "$GAMEDIR/log.txt") 2>&1
echo "=== Kero Blaster v2.4 BYOF box64+WestonPack (salida PID exacto; menu in-game fiable) ==="
if ! [ "$DISPLAY_WIDTH" -gt 0 ] 2>/dev/null || ! [ "$DISPLAY_HEIGHT" -gt 0 ] 2>/dev/null; then
  _fb=$(cat /sys/class/graphics/fb0/virtual_size 2>/dev/null); DISPLAY_WIDTH=${_fb%,*}; DISPLAY_HEIGHT=${_fb#*,}
fi
if ! [ "$DISPLAY_WIDTH" -gt 0 ] 2>/dev/null || ! [ "$DISPLAY_HEIGHT" -gt 0 ] 2>/dev/null; then DISPLAY_WIDTH=640; DISPLAY_HEIGHT=480; fi
export DISPLAY_WIDTH DISPLAY_HEIGHT
echo "CFW_NAME=$CFW_NAME directory=$directory DISPLAY=${DISPLAY_WIDTH}x${DISPLAY_HEIGHT}"
free -m 2>/dev/null || true
find "$GAMEDIR/gamedata" -maxdepth 2 -mindepth 1 -print 2>/dev/null | sort || true
# v2.0 (log RG v1.9): el rsc_k de Windows NO sirve entero: le faltan
# img/button2.png e img/inputIcons.png (solo depot macOS 292502); el juego
# carga la barra, audio fake escribe bien y sale con "load tex: button2".
# Si la app macOS esta en gamedata, fusionar SOLO archivos que falten
# (sin pisar profile/debuglog guardados).
MAC_RSC="$GAMEDIR/gamedata/KeroBlaster.app/Contents/Resources/rsc_k"
if [ -d "$MAC_RSC" ]; then
  mkdir -p "$GAMEDIR/gamedata/rsc_k"
  echo "fusionando rsc_k macOS (solo faltantes) desde KeroBlaster.app"
  cp -rn "$MAC_RSC/." "$GAMEDIR/gamedata/rsc_k/" 2>/dev/null || cp -r "$MAC_RSC/." "$GAMEDIR/gamedata/rsc_k/"
fi
for _need in img/button2.png img/inputIcons.png; do
  if [ ! -f "$GAMEDIR/gamedata/rsc_k/$_need" ]; then
    echo "FALTAN DATOS MACOS: rsc_k/$_need no existe (el rsc_k de Windows no lo trae)"
    echo "Copia la carpeta rsc_k de depot_292502/KeroBlaster.app/Contents/Resources/ ENCIMA de ports/keroblaster/gamedata/rsc_k/ (sin borrar profile/)"
    pm_message "Falta rsc_k macOS: copia rsc_k de depot_292502 KeroBlaster.app Contents Resources encima de ports/keroblaster/gamedata/rsc_k/"
    sleep 8; pm_finish; exit 1
  fi
done
echo "datos rsc_k macOS OK: button2.png e inputIcons.png presentes"
# v2.2: interface_mode=1 (iconos de mando) dejo el juego sordo a las teclas
# en RG v2.1: el log registra KEYDOWN correctos (flechas/Z/X/A/S) y el
# juego no reacciona. El ELF solo lee teclado SDL, asi que el modo mando
# no sirve aqui: sembrar 0 (teclado, iconos de teclado) salvo
# conf/gamepad-icons experimental. scaling_mode byte: !=1 es fill 720x480
# recortando lados en 640x480; el shim encaja ese blit a 640x427 entero, asi
# que se deja en 0 salvo conf/stretch (1 = estirar a panel deformando 3:2).
PROFILE="$GAMEDIR/gamedata/rsc_k/profile"; mkdir -p "$PROFILE"
if [ -f "$CONFDIR/gamepad-icons" ]; then
  printf '\001\000\000\000' > "$PROFILE/interface_mode.bin"
  echo "profile: interface_mode=1 EXPERIMENTAL iconos de mando (v2.1: teclas ignoradas)"
else
  printf '\000\000\000\000' > "$PROFILE/interface_mode.bin"
  echo "profile: interface_mode=0 (teclado jugable; conf/gamepad-icons experimental)"
fi
if [ -f "$CONFDIR/stretch" ]; then printf '\001' > "$PROFILE/scaling_mode.bin"; echo "profile: scaling_mode=1 (estirar a panel)"
else printf '\000' > "$PROFILE/scaling_mode.bin"; echo "profile: scaling_mode=0 (fill encajado por shim sin recorte)"; fi
for _pf in interface_mode.bin scaling_mode.bin fullscreen.bin screensize.bin; do
  [ -f "$PROFILE/$_pf" ] && echo "profile $_pf: $(od -An -tu1 "$PROFILE/$_pf" | tr -s ' ')"
done
# v2.1: el fake ALSA vive en shim/fake/ para que la pasada de audio real no
# lo cargue por la ruta. Un parche no borra el de v2.0: limpiar el venenoso.
if [ -f "$GAMEDIR/shim/libasound.so.2" ] && [ -f "$GAMEDIR/shim/fake/libasound.so.2" ]; then
  rm -f "$GAMEDIR/shim/libasound.so.2"; echo "limpieza: shim/libasound.so.2 de v2.0 retirado (ahora shim/fake/)"
fi
PLAYER=""
for _c in TheGame_NFML TheGame keroblaster YHTWTG game; do
  [ -f "$GAMEDIR/gamedata/$_c" ] && PLAYER="$GAMEDIR/gamedata/$_c" && break
done
if [ -z "$PLAYER" ]; then
  # cualquier ELF x86_64 en raiz de gamedata
  for _f in "$GAMEDIR"/gamedata/*; do
    [ -f "$_f" ] || continue
    _m=$(dd if="$_f" bs=1 count=5 2>/dev/null | od -An -tu1 | tr -s ' ')
    case "$_m" in *"127 69 76 70 2"*) PLAYER="$_f"; break;; esac
  done
fi
echo "Player=$PLAYER"
chmod +x "$GAMEDIR/box64/box64" "$PLAYER" 2>/dev/null
if [ -z "$PLAYER" ] || [ ! -x "$PLAYER" ]; then
  echo "FALTAN DATOS: no hay KeroBlaster ELF x86_64 en gamedata/"
  echo "Baja el depot Linux gratis con download_depot 292500 292502 y copia TODO su contenido suelto en ports/keroblaster/gamedata/"
  pm_message "Faltan datos: download_depot 292500 292502, copia KeroBlaster libsteam_api.so rsc_k a ports/keroblaster/gamedata/"
  sleep 5; pm_finish; exit 1
fi
[ -f "$GAMEDIR/gamedata/steam_appid.txt" ] || echo "292500" > "$GAMEDIR/gamedata/steam_appid.txt" 2>/dev/null || true
bind_directories "$HOME/.local/share/KeroBlaster" "$GAMEDIR/savedata" 2>/dev/null || true
mkdir -p "$HOME/.steam/root" 2>/dev/null; [ -f "$HOME/.steam/root/steam.sh" ] || printf '#!/bin/sh\nexit 0\n' > "$HOME/.steam/root/steam.sh" 2>/dev/null; chmod +x "$HOME/.steam/root/steam.sh" 2>/dev/null
export SteamAppId=292500 SteamGameId=292500
export SDL_GAMECONTROLLERCONFIG="$sdl_controllerconfig"
if [ ! -f "$CONFDIR/no-swap-buttons" ]; then
  SDL_GAMECONTROLLERCONFIG=$(echo "$sdl_controllerconfig" | sed -e 's/a:b\([0-9]*\),b:b\([0-9]*\)/a:b\2,b:b\1/' -e 's/x:b\([0-9]*\),y:b\([0-9]*\)/x:b\2,y:b\1/')
  export SDL_GAMECONTROLLERCONFIG
fi
echo "SDL_GAMECONTROLLERCONFIG=$SDL_GAMECONTROLLERCONFIG"
GOV_OLD=""
if [ -f "$CONFDIR/perf" ]; then
  for _g in /sys/devices/system/cpu/cpu*/cpufreq/scaling_governor; do
    [ -w "$_g" ] || continue
    [ -z "$GOV_OLD" ] && GOV_OLD=$(cat "$_g" 2>/dev/null)
    echo performance > "$_g" 2>/dev/null
  done
  echo "perf: governor performance (antes: $GOV_OLD)"
fi
weston_dir=/tmp/weston; $ESUDO mkdir -p "${weston_dir}"; weston_runtime="weston_pkg_0.2"
if [ ! -f "$controlfolder/libs/${weston_runtime}.squashfs" ]; then
  if [ ! -f "$controlfolder/harbourmaster" ]; then pm_message "This port requires the latest PortMaster to run, please go to https://portmaster.games/ for more info."; sleep 5; exit 1; fi
  $ESUDO $controlfolder/harbourmaster --quiet --no-check runtime_check "${weston_runtime}.squashfs"
fi
if [[ "$PM_CAN_MOUNT" != "N" ]]; then $ESUDO umount "${weston_dir}" 2>/dev/null; fi
$ESUDO mount "$controlfolder/libs/${weston_runtime}.squashfs" "${weston_dir}"
BOX64_LOG=0; [ -f "$CONFDIR/box64-log" ] && BOX64_LOG=1
BOX64_DYNAREC=1; [ -f "$CONFDIR/no-dynarec" ] && BOX64_DYNAREC=0
echo "box64: LOG=$BOX64_LOG DYNAREC=$BOX64_DYNAREC"
RUNNER="$GAMEDIR/run-player.sh"
# v2.4: el runner registra su PID y el PID exacto de box64 en archivos.
# El kill por nombre (pkill -x box64 / killall box64) no alcanzo el juego
# en v2.2/v2.3: gptokeyb moria en el combo y el juego quedaba vivo sin
# traductor de mando. Con PID exacto no dependemos del comm del proceso
# (box64 puede presentarse con el nombre del invitado) ni de que pkill
# exista en el firmware.
{ echo '#!/bin/sh'
  printf 'cd %q || exit 1\n' "$GAMEDIR/gamedata"
  echo 'echo "runner: pwd=$(pwd) DISPLAY=$DISPLAY"'
  printf 'echo $$ > %q\n' "$GAMEDIR/.runner.pid"
  printf '%q %q "$@" &\n' "$GAMEDIR/box64/box64" "$PLAYER"
  echo '_bp=$!'
  printf 'echo $_bp > %q\n' "$GAMEDIR/.box64.pid"
  echo 'echo "runner: box64 pid=$_bp runner pid=$$"'
  echo 'wait $_bp'
  echo '_e=$?'
  printf 'printf "%%s\\n" "$_e" > %q\n' "$GAMEDIR/.last-exit"
  echo 'echo "runner: exit real del juego=$_e"'
  echo 'exit $_e'; } > "$RUNNER"
chmod +x "$RUNNER"
echo "Runner generado: $(cat "$RUNNER")"
# v2.1: Select+Start no salia en v2.0. gptokeyb con entorno limpio: sin
# LD_PRELOAD de shim, sin mapping a/b x/y intercambiado (eso es para el
# juego SDL, gptokeyb lee posiciones) y .gptk con formato [controls] y
# nombres back/start que reconoce el combo de matar.
# v2.4 (nueva): Select+Start DESACTIVADO por defecto. En RG el combo
# mataba gptokeyb y el juego quedaba vivo sin traductor de mando
# (controles desactivados), asi que se lanza el binario gptokeyb sin
# el -1 <app> de $GPTOKEYB: Select+Start no mata nada. Se sale por el
# menu in-game (Start = pausa -> menu del juego -> salir), via
# confirmada en hardware. Solo si existe conf/combo-exit se reactiva
# el combo de matar (experimental, no recomendado).
if [ -f "$CONFDIR/combo-exit" ]; then
  env -u LD_PRELOAD -u BOX64_LD_PRELOAD SDL_GAMECONTROLLERCONFIG="$sdl_controllerconfig" \
    $GPTOKEYB "box64" -c "$GAMEDIR/keroblaster.gptk" &
  GPTK_PID=$!
  echo "gptokeyb pid=$GPTK_PID combo Select+Start ACTIVADO por conf/combo-exit (experimental)"
else
  GPTK_BIN=$(echo "$GPTOKEYB" | awk '{print $1}')
  env -u LD_PRELOAD -u BOX64_LD_PRELOAD SDL_GAMECONTROLLERCONFIG="$sdl_controllerconfig" \
    "$GPTK_BIN" -c "$GAMEDIR/keroblaster.gptk" &
  GPTK_PID=$!
  echo "gptokeyb pid=$GPTK_PID SIN combo Select+Start (desactivado por defecto): salir por menu in-game Start->menu->salir"
fi
pm_platform_helper "$GAMEDIR/box64/box64"
# v2.3: en v2.2, Select+Start dejaba los controles pillados y habia que
# salir por el menu del juego. Causa probable doble: back y start iban
# mapeados a Esc (pausa + tecla que puede quedar pillada en uinput) y el
# kill de gptokeyb no siempre alcanza al box64 que corre bajo
# westonwrap/sudo; si gptokeyb muere tras el combo y el juego sigue vivo,
# nadie traduce el mando y todo queda pillado. Ahora: back sin tecla en
# el .gptk (el combo lo detecta gptokeyb por boton, no por tecla), y el
# lanzador vigila: si gptokeyb muere con el juego vivo, mata box64/runner
# el mismo (con sudo si hace falta), suelta teclas cerrando gptokeyb y
# marca salida por combo para no relanzar el fallback de audio.
EXIT_VIA_COMBO=0
log_procs() {
  echo "--- procesos (salida) ---"
  ps -o pid,ppid,user,comm,args 2>/dev/null | grep -E 'box64|KeroBlaster|run-player|weston|crusty|gptokeyb' | grep -v grep
  for _pf in "$GAMEDIR/.box64.pid" "$GAMEDIR/.runner.pid"; do
    [ -f "$_pf" ] && echo "$_pf=$(cat "$_pf" 2>/dev/null) comm=$(cat /proc/$(cat "$_pf" 2>/dev/null)/comm 2>/dev/null)"
  done
  echo "--- fin procesos ---"
}
kill_pid_hard() {
  _kp=$1
  [ -n "$_kp" ] || return 0
  [ -d "/proc/$_kp" ] || return 0
  echo "salida: kill -TERM pid=$_kp comm=$(cat /proc/$_kp/comm 2>/dev/null)"
  $ESUDO kill -TERM "$_kp" 2>/dev/null; kill -TERM "$_kp" 2>/dev/null
  sleep 1
  if [ -d "/proc/$_kp" ]; then
    echo "salida: pid=$_kp sigue vivo, kill -KILL"
    $ESUDO kill -KILL "$_kp" 2>/dev/null; kill -KILL "$_kp" 2>/dev/null
  fi
}
kill_game_tree() {
  echo "salida: matando juego por PID exacto y soltando teclas"
  log_procs
  kill_pid_hard "$(cat "$GAMEDIR/.box64.pid" 2>/dev/null)"
  kill_pid_hard "$(cat "$GAMEDIR/.runner.pid" 2>/dev/null)"
  # Respaldo por nombre, sin depender de pkill (puede no existir en Knulli)
  $ESUDO killall -TERM box64 KeroBlaster 2>/dev/null; killall -TERM box64 KeroBlaster 2>/dev/null
  sleep 1
  $ESUDO killall -9 box64 KeroBlaster 2>/dev/null; killall -9 box64 KeroBlaster 2>/dev/null
  [ -n "$GAME_PID" ] && kill_pid_hard "$GAME_PID"
  log_procs
}
stop_gptokeyb() {
  if [ -n "$GPTK_PID" ] && kill -0 "$GPTK_PID" 2>/dev/null; then
    echo "salida: cerrando gptokeyb pid=$GPTK_PID (suelta teclas uinput)"
    kill -TERM "$GPTK_PID" 2>/dev/null
    sleep 1
    kill -KILL "$GPTK_PID" 2>/dev/null
  fi
  $ESUDO killall -9 gptokeyb 2>/dev/null; killall -9 gptokeyb 2>/dev/null
}
run_game() {
  echo "=== Pasada superficie ${DISPLAY_WIDTH}x${DISPLAY_HEIGHT} extra: $* ==="
$ESUDO env WRAPPED_LIBRARY_PATH="/usr/lib" \
  CRUSTY_RESOLUTION="${DISPLAY_WIDTH}x${DISPLAY_HEIGHT}" CRUSTY_GLES=32 SDL_RENDER_VSYNC=0 \
  CRUSTY_FPS=1 CRUSTY_SHOW_CURSOR=0 WESTON_HEADLESS_WIDTH="$DISPLAY_WIDTH" WESTON_HEADLESS_HEIGHT="$DISPLAY_HEIGHT" \
  $weston_dir/westonwrap.sh headless noop kiosk crusty_glx_gl4es \
  BOX64_LD_LIBRARY_PATH="$BOX64_LD_PATH" KERO_PANEL_W="$DISPLAY_WIDTH" KERO_PANEL_H="$DISPLAY_HEIGHT" BOX64_EMULATED_LIBS="$EMU_LIBS" ALSA_CONFIG_PATH="$ALSA_CFG" BOX64_LOG="$BOX64_LOG" BOX64_DYNAREC="$BOX64_DYNAREC" BOX64_DLSYM_ERROR="$BOX64_LOG" \
  BOX64_DYNAREC_BIGBLOCK=2 BOX64_DYNAREC_FORWARD=512 BOX64_DYNAREC_STRONGMEM=0 BOX64_DYNAREC_SAFEFLAGS=0 \
  BOX64_DYNAREC_FASTNAN=1 BOX64_DYNAREC_FASTROUND=1 BOX64_DYNAREC_CALLRET=1 BOX64_SHOWSEGV=1 BOX64_SHOWBT=1 BOX64_ALLOWMISSINGLIBS=1 \
  LIBGL_NOBANNER=1 LIBGL_NOERROR=1 LIBGL_FORCE16BITS=1 LIBGL_MIPMAP=3 LIBGL_NOHIGHP=1 LIBGL_RECYCLEFBO=0 LIBGL_BATCH=1 LIBGL_VSYNC=0 \
  SteamAppId=292500 SteamGameId=292500 KERO_FAKE_ALSA_QUIET=1 BOX64_LD_PRELOAD="$GAMEDIR/shim/libkero-shim.so" \
  HOME="$HOME" XDG_DATA_HOME="$HOME/.local/share" XDG_CONFIG_HOME="$HOME/.config" \
  "$@" "$RUNNER" &
  GAME_PID=$!
  echo "juego pid=$GAME_PID gptokeyb pid=$GPTK_PID"
  # /proc y no kill -0: el juego puede correr como root via sudo/westonwrap
  # y kill -0 daria EPERM aunque este vivo, saliendo del bucle al instante.
  _wi=0
  while [ -d "/proc/$GAME_PID" ]; do
    _wi=$((_wi+1))
    [ "$_wi" = "4" ] && log_procs
    _gstate=$(awk '{print $3}' "/proc/$GPTK_PID/stat" 2>/dev/null)
    if [ -n "$GPTK_PID" ] && { ! kill -0 "$GPTK_PID" 2>/dev/null || [ "$_gstate" = "Z" ]; }; then
      echo "salida: gptokeyb murio con el juego vivo; el lanzador cierra el juego"
      EXIT_VIA_COMBO=1
      kill_game_tree
      break
    fi
    sleep 1
  done
  wait "$GAME_PID" 2>/dev/null
  _gw=$?
  echo "juego terminado wait=$_gw salida_por_combo=$EXIT_VIA_COMBO"
  return 0
}
read_exit() {
  EXIT_CODE=$(cat "$GAMEDIR/.last-exit" 2>/dev/null | tr -cd '0-9')
  [ -n "$EXIT_CODE" ] || EXIT_CODE=1
  echo "exit real del juego: $EXIT_CODE"
}
rm -f "$GAMEDIR/.last-exit" "$GAMEDIR/.box64.pid" "$GAMEDIR/.runner.pid"
# v1.8: miniaudio abre dmix:0/dmix:0,0 (modo compartido); override sin @args
# rechazaba el parametro (Unknown PCM dmix:0, reproducido en host con libasound
# real). Ahora @args [CARD DEV] en dmix/dsnoop y [CARD] en sysdefault, verificado
# en host abriendo default/dmix:0/dmix:0,0/dsnoop:0/dsnoop:0,0/sysdefault:0.
# v1.6: log instalacion limpia 25-12: config ya parseaba (sin Unexpected/Unknown),
# pero miniaudio enumera dmix/dsnoop y pcm_direct no crea semaforo IPC en Knulli;
# despues dlclose y box64 disfraza el segfault como exit 0, asi que la pasada 2
# nunca entraba. Ahora: overrides de dmix/dsnoop/default/sysdefault a hw directo,
# y reintento si exit!=0 O la sesion dura <12 s (crash de carga), no solo por exit.
ALSA_SYS=""
for _a in /usr/share/alsa/alsa.conf /etc/alsa/alsa.conf; do
  [ -f "$_a" ] && ALSA_SYS="$_a" && break
done
cat > "$GAMEDIR/asound-hw.conf" <<'EOF'
pcm.!default { type plug slave.pcm "hw:0,0" }
pcm.!dmix { @args [ CARD DEV ] @args.CARD { type integer } @args.DEV { type integer } type plug slave.pcm "hw:0,0" }
pcm.!dsnoop { @args [ CARD DEV ] @args.CARD { type integer } @args.DEV { type integer } type plug slave.pcm "hw:0,0" }
pcm.!sysdefault { @args [ CARD ] @args.CARD { type integer } type plug slave.pcm "hw:0,0" }
ctl.!default { type hw card 0 }
EOF
cat > "$GAMEDIR/asound-null.conf" <<'EOF'
pcm.!default { type null }
pcm.!dmix { @args [ CARD DEV ] @args.CARD { type integer } @args.DEV { type integer } type null }
pcm.!dsnoop { @args [ CARD DEV ] @args.CARD { type integer } @args.DEV { type integer } type null }
pcm.!sysdefault { @args [ CARD ] @args.CARD { type integer } type null }
ctl.!default { type null }
EOF
if [ -n "$ALSA_SYS" ]; then ALSA_CFG_HW="$ALSA_SYS:$GAMEDIR/asound-hw.conf"; ALSA_CFG_NULL="$ALSA_SYS:$GAMEDIR/asound-null.conf";
else ALSA_CFG_HW="$GAMEDIR/asound-hw.conf"; ALSA_CFG_NULL="$GAMEDIR/asound-null.conf"; fi
ALSA_CFG="$ALSA_CFG_HW"; export ALSA_CFG
echo "alsa: ALSA_CONFIG_PATH=$ALSA_CFG"
cat "$GAMEDIR/asound-hw.conf"
run_timed() {
  _t0=$(date +%s)
  run_game
  read_exit
  _t1=$(date +%s); DUR=$((_t1-_t0))
  echo "duracion sesion: ${DUR}s exit=$EXIT_CODE"
}
needs_retry() {
  [ "$EXIT_VIA_COMBO" = "1" ] && return 1
  [ -f "$CONFDIR/no-retry" ] && return 1
  [ "$EXIT_CODE" -ne 0 ] && return 0
  [ "$DUR" -lt 12 ] && return 0
  return 1
}
# v1.8: log RG v1.7: pasada real dlclose(libasound)+segfault sin abrir PCM;
# pasada falsa abre/prepara/enumera y dlclose+segfault disfrazado. Patron
# comun v1.1-v1.7: crash justo al descargar backend bajo box64. El shim
# ahora ignora dlclose (fuga segura) y el falso funcional va primero.
# Pasada 1: libasound nulo funcional con mmap (sin sonido, con dispositivo)
# v2.1 audio, una variable: primero ALSA real hw directo (config @args
# verificada en host, dlclose ignorado por shim, fake pulse descartado).
# Si cae pronto (exit!=0 o <12s sin llegar a 120 presents), segunda pasada
# con fake ALSA funcional sin sonido, como v2.0 que ya arranco en RG.
# conf/no-sound = solo fake. conf/real-audio-only = sin fallback.
ALSA_CFG="$ALSA_CFG_HW"
if [ -f "$CONFDIR/no-sound" ]; then
  EMU_LIBS="libpulse.so.0:libasound.so.2"
  BOX64_LD_PATH="$GAMEDIR/shim/fake:$GAMEDIR/shim:$GAMEDIR/box64/lib:$GAMEDIR/gamedata:./"
  echo "audio: conf/no-sound, pasada fake ALSA sin sonido"
  run_timed
else
  # v2.2: v2.1 ALSA real abrio y vivio 29 s sin errores pero sin sonido.
  # Wrapper shim/real/libasound.so.2 reenvia al libasound del firmware
  # forzando RW_INTERLEAVED sin mmap (leccion Momodora mmap=false) y
  # registra open/set_access/writei con pico. conf/no-alsa-wrapper = directo.
  if [ -f "$CONFDIR/no-alsa-wrapper" ]; then
    EMU_LIBS="libpulse.so.0"
    BOX64_LD_PATH="$GAMEDIR/shim:$GAMEDIR/box64/lib:$GAMEDIR/gamedata:./"
    echo "audio: pasada 1 ALSA real hw:0,0 directo sin wrapper"
  else
    EMU_LIBS="libpulse.so.0:libasound.so.2"
    BOX64_LD_PATH="$GAMEDIR/shim/real:$GAMEDIR/shim:$GAMEDIR/box64/lib:$GAMEDIR/gamedata:./"
    echo "audio: pasada 1 ALSA real hw:0,0 via wrapper RW sin mmap"
  fi
  command -v aplay >/dev/null 2>&1 && aplay -l 2>/dev/null | head -n 20
  command -v amixer >/dev/null 2>&1 && amixer -c 0 sget Master 2>/dev/null | head -n 12
  command -v amixer >/dev/null 2>&1 && amixer -c 0 sget PCM 2>/dev/null | head -n 12
  run_timed
  _presents=$(grep -c "SDL_RenderPresent" "$GAMEDIR/log.txt" 2>/dev/null)
  echo "audio: presents registrados en log=$_presents"
  if needs_retry && ! grep -q "SDL_RenderPresent n=600" "$GAMEDIR/log.txt" 2>/dev/null && [ ! -f "$CONFDIR/real-audio-only" ]; then
    echo "audio: pasada 1 no aguanto (exit=$EXIT_CODE dur=${DUR}s), fallback fake ALSA sin sonido"
    $ESUDO $weston_dir/westonwrap.sh cleanup
    EMU_LIBS="libpulse.so.0:libasound.so.2"
    BOX64_LD_PATH="$GAMEDIR/shim/fake:$GAMEDIR/shim:$GAMEDIR/box64/lib:$GAMEDIR/gamedata:./"
    run_timed
  else
    echo "audio: pasada 1 ALSA real aguanto la sesion (o sin fallback); si sono, es sonido real"
  fi
fi
stop_gptokeyb
$ESUDO $weston_dir/westonwrap.sh cleanup
if [ -n "$GOV_OLD" ]; then
  for _g in /sys/devices/system/cpu/cpu*/cpufreq/scaling_governor; do [ -w "$_g" ] && echo "$GOV_OLD" > "$_g" 2>/dev/null; done
  echo "perf: governor restaurado a $GOV_OLD"
fi
echo "=== debuglog del juego (rsc_k/debuglog) ==="
ls -la "$GAMEDIR/gamedata/rsc_k/debuglog" 2>/dev/null || echo "sin carpeta debuglog"
for _d in "$GAMEDIR"/gamedata/rsc_k/debuglog/*.dbg*; do [ -f "$_d" ] && echo "--- $_d ---" && tail -n 60 "$_d"; done
echo "=== profile ==="; ls -la "$GAMEDIR/gamedata/rsc_k/profile" 2>/dev/null || echo "sin carpeta profile"
echo "Kero Blaster exit code: $EXIT_CODE"
if [[ "$PM_CAN_MOUNT" != "N" ]]; then $ESUDO umount "${weston_dir}" 2>/dev/null; fi
pm_finish
