# M5Spot para M5Stack Core2 (Arduino IDE)

Visor y mando de **Spotify** para el **M5Stack Core2**. Muestra en la pantalla
la canción que está sonando en tu cuenta de Spotify (en el móvil, el PC o
cualquier altavoz), con título, artista y carátula, y te deja controlarla:

- Botones táctiles de abajo: **anterior · pausa/play · siguiente**.
- Opcional: sensor de gestos **PAJ7620** en el puerto I2C. Mano a la
  izquierda o a la derecha cambia de canción, arriba o abajo pausa, y acercar o
  alejar la mano sube o baja el volumen.

Pausar, saltar canción y cambiar el volumen necesitan **Spotify Premium**.

## Proyecto original

| | |
|---|---|
| Proyecto | **M5Spot**, cliente de la API web de Spotify para M5Stack |
| Autor | **Cosmic Mac** (CosmicMac), 2018 |
| GitHub | <https://github.com/CosmicMac/M5Spot> |
| Licencia | MIT |

El original es para el M5Stack básico y se compila con PlatformIO. Esta versión:

- funciona en el **Core2** usando la librería **M5Unified** (pantalla, botones
  táctiles y JPEG);
- es un sketch de **Arduino IDE**; la página web y los logos van dentro de
  `assets.h`, así que no hay que subir nada a SPIFFS;
- usa ArduinoJson 7 y las librerías Async de ESP32Async;
- cambia la dirección de retorno de Spotify a `http://127.0.0.1:8888/callback/`,
  porque Spotify ya no acepta `http://m5spot.local`;
- añade el sensor de gestos, el control de volumen y títulos en negrita.

Se distribuye bajo la misma licencia MIT (ver [LICENSE](LICENSE)).

## Cómo funciona

1. Al arrancar se conecta a la wifi que pongas en `secrets.h` y muestra su IP
   en la pantalla.
2. Abre un pequeño servidor web en el puerto 80. La primera vez, al entrar en
   `http://<IP-del-Core2>/` te manda a Spotify para que le des permiso.
3. Spotify devuelve un código que el Core2 cambia por un *token*. El token de
   renovación se guarda en la memoria de la placa, así que no hay que volver a
   autorizar cada vez que se enciende.
4. Cada 5 segundos pregunta a Spotify qué está sonando. Si cambia la canción,
   descarga la carátula a la **microSD** y la dibuja con el título y el artista.
5. Los botones y los gestos mandan a Spotify las órdenes de siguiente,
   anterior, pausa o volumen.

Con la placa encendida, la página `http://<IP-del-Core2>/` muestra una consola
con lo que va haciendo. También hay accesos directos:

| Dirección | Qué hace |
|---|---|
| `/next`, `/previous`, `/toggle` | Siguiente, anterior, pausa/play |
| `/resettoken` | Borra el permiso de Spotify y reinicia |
| `/resetwifi` | Borra la wifi guardada y reinicia |

## Material

- M5Stack Core2.
- Tarjeta **microSD** (sin ella se para al arrancar).
- Opcional: sensor de gestos PAJ7620 (unidad Gesture de M5Stack) conectado por I2C.
- Una cuenta de Spotify y una wifi de **2,4 GHz**.

## Configuración

Las contraseñas y claves **no están en el repositorio**: van en `secrets.h`,
que git ignora y que se crea a mano a partir de la plantilla. Nunca subas
`secrets.h`, ni un `.bin` compilado, a GitHub: el `.bin` lleva las claves dentro.

### 1. Crear la app de Spotify

1. Entra en el [panel de desarrolladores de Spotify](https://developer.spotify.com/dashboard/)
   con tu cuenta y pulsa **Create app**.
2. En **Redirect URIs** añade exactamente:
   `http://127.0.0.1:8888/callback/`
3. Marca **Web API**, guarda y apunta el **Client ID** y el **Client Secret**.

### 2. Wifi y claves

En la carpeta del sketch, copia la plantilla:

```powershell
Copy-Item secrets.example.h secrets.h
```

Abre `secrets.h` y rellena las cuatro líneas:

```c
#define WIFI_SSID   "nombre-de-tu-wifi"
#define WIFI_PASS   "contraseña-de-tu-wifi"
#define SPTF_ID     "client-id-de-tu-app-spotify"
#define SPTF_SECRET "client-secret-de-tu-app-spotify"
```

El resto de ajustes (cada cuánto pregunta a Spotify, la dirección de retorno)
están en `config.h` y normalmente no hay que tocarlos.

## Compilar y grabar

1. Instala el paquete de placas **M5Stack** en Arduino IDE
   (Herramientas > Placa > Gestor de tarjetas, busca «M5Stack»).
2. Instala las librerías (Programa > Incluir librería > Administrar bibliotecas):

   | Librería | Autor |
   |---|---|
   | M5Unified | M5Stack |
   | ArduinoJson (v7) | Benoit Blanchon |
   | ESP Async WebServer | ESP32Async |
   | Async TCP | ESP32Async |
   | RevEng PAJ7620 | Aaron S. Crandall (solo para el sensor de gestos) |

   Si no tienes el sensor de gestos, borra la línea `#define WITH_PAJ7620` del
   `.ino` y no hace falta esa librería.
3. Abre `M5Spot_Arduino.ino`.
4. **Herramientas > Placa > M5Stack > M5Core2**.
5. **Herramientas > Partition Scheme > Default**.
6. **Herramientas > Puerto**: el COM del Core2.
7. Pulsa **Subir**.

## Primera vez: autorizar Spotify

1. Pon la microSD en el Core2 y enciéndelo.
2. Apunta la IP que sale en la pantalla.
3. En el navegador abre `http://<IP-del-Core2>/`: te lleva a Spotify.
4. Acepta. El navegador irá a `http://127.0.0.1:8888/callback/?code=...` y
   fallará; es normal.
5. En la barra de direcciones cambia `127.0.0.1:8888` por la IP del Core2 y
   pulsa Enter.

Desde ese momento ya muestra lo que suena. Si grabas otro firmware en el Core2
y luego vuelves a este, repite estos pasos.
