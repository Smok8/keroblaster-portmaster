# Kero Blaster — guía de gamedata (BYOF)

Esta guía deja tu copia de Steam lista para el port v2.4 de RG H700. El truco está en el depot: Steam anuncia Windows y macOS, pero en la raíz del depot macOS viene escondido un ejecutable Linux x86_64, y dentro de la app macOS está el `rsc_k` completo. Hay que mezclar ambas cosas; el `rsc_k` de Windows solo no sirve.

## 1. Descarga el depot macOS

Necesitas Kero Blaster en tu biblioteca de Steam. En Windows:

1. Pulsa `Win+R`, escribe `steam://open/console` y Enter. Se abre la pestaña **Console** dentro de Steam.
2. Pega este comando y espera a que termine:

```text
download_depot 292500 292502
```

No hace falta descargar el depot Windows 292501 para este port. Si Steam avisa de un error de symlink al final en Windows, revisa igualmente la carpeta: en la copia probada los datos llegaron completos y lo que faltaba eran enlaces del framework, no el juego.

## 2. Localiza los archivos en tu PC

Con Steam en la ruta habitual, el depot queda aquí:

```text
C:\Program Files (x86)\Steam\steamapps\content\app_292500\depot_292502\
```

Si tu Steam está en otra unidad o carpeta, busca dentro de ella `steamapps\content\app_292500\depot_292502\`.

De ahí necesitas tres cosas:

| Qué | Ruta completa habitual |
|---|---|
| Ejecutable Linux | `C:\Program Files (x86)\Steam\steamapps\content\app_292500\depot_292502\KeroBlaster` |
| Librería Steam | `C:\Program Files (x86)\Steam\steamapps\content\app_292500\depot_292502\libsteam_api.so` |
| Datos completos | `C:\Program Files (x86)\Steam\steamapps\content\app_292500\depot_292502\KeroBlaster.app\Contents\Resources\rsc_k` |

Ojo con el ejecutable: es el archivo suelto `KeroBlaster` de la raíz del depot, **no** el de dentro de `KeroBlaster.app\Contents\MacOS\`.

## 3. Copia a la consola

Instala primero el zip completo por **autoinstall**. Después copia a la tarjeta, quedando así:

```text
ports/keroblaster/gamedata/KeroBlaster
ports/keroblaster/gamedata/libsteam_api.so
ports/keroblaster/gamedata/rsc_k/...
```

La carpeta `rsc_k` va entera, con todas sus subcarpetas. Si ya tenías un `rsc_k` de Windows puesto, copia el macOS **encima** y reemplaza cuando pregunte; no borres `rsc_k/profile/` si ya tenías partida o ajustes. Como alternativa, puedes copiar toda `KeroBlaster.app` dentro de `gamedata/` y el lanzador fusionará solo los archivos que falten.

## 4. Lanza y comprueba

Lanza **Kero Blaster** desde Ports. Debe pasar la barra de carga, verse la imagen entera centrada, responder el mando y sonar.

Controles: cruceta/stick mover y apuntar, **B** salto, **Y/A** disparo, **X/R** arma siguiente, **L** arma anterior, **Start** pausa/menú y salir desde ahí (Select+Start viene desactivado por defecto en v2.4: desactivaba los controles). Los iconos internos salen como teclado; es normal en este ejecutable.

## Errores típicos

- **Sale tras la barra de carga**: casi seguro pusiste el `rsc_k` de Windows. Le faltan `img/button2.png` e `img/inputIcons.png`. Copia encima el `rsc_k` macOS de la ruta completa de arriba.
- **Mensaje de que faltan datos macOS**: falta uno de esos dos PNG; revisa que copiaste la carpeta `rsc_k` de `KeroBlaster.app\Contents\Resources\`, no otra.
- **No encuentra el juego**: revisa que `KeroBlaster` y `libsteam_api.so` están sueltos en `ports/keroblaster/gamedata/`, no dentro de una subcarpeta extra.
- **Sin sonido en otra consola**: el lanzador debería relanzar sin sonido si la pasada ALSA real cae pronto. Copia `ports/keroblaster/log.txt` entero, con consola y firmware, antes de relanzar.

Probado en RG40XX H/Knulli con controles y sonido confirmados. ROCKNIX sin probar todavía.

Enlace del juego: https://store.steampowered.com/app/292500/?l=spanish&snr=1_5_9__413
