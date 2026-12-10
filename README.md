# Simulador de tráfico urbano

Proyecto de Computación Paralela de cuarto semestre de Ingeniería de Software en la ESPE. Este avance del segundo parcial simula el tránsito en una avenida que conecta dos intersecciones de una red ficticia. La simulación se ejecuta de forma secuencial y usa semáforos de tiempos fijos. OpenMP y el control adaptativo están planificados para el tercer parcial.

## Funcionalidades implementadas

- La escena inicial tiene cuatro vehículos en la avenida y dos en cada calle vertical. Los de la avenida avanzan de izquierda a derecha y los de las calles verticales avanzan hacia abajo. Todos son del mismo tipo y se dibujan con carrocería, ruedas y ventanas.
- La escena incluye marcas viales, flechas de dirección, líneas de detención y cuatro semáforos con luces roja, amarilla y verde.
- Cada cruce coordina el semáforo de la avenida y el de su calle vertical para que nunca estén en verde al mismo tiempo. El segundo cruce lleva dos segundos de adelanto en el ciclo.
- Un vehículo espera en la línea hasta que tenga verde, espacio para salir completamente sin perder la separación mínima y el acceso perpendicular haya despejado el cruce. Los vehículos que ya rebasaron la línea siguen avanzando aunque cambie la luz.
- Los vehículos llegan uno a uno por la izquierda de la avenida y por la parte superior de cada calle vertical. Cada vehículo se retira en cuanto sale por completo del área vial.
- La intensidad seleccionada determina cuándo empiezan a llegar los vehículos y el intervalo entre llegadas en cada recorrido.
- La pausa congela los vehículos, las fases de los semáforos y las llegadas mientras la ventana sigue dibujando y respondiendo. Al reanudar, todo continúa desde el mismo punto.
- El reinicio recupera los vehículos iniciales, descarta los que llegaron después, vuelve a programar las llegadas desde cero y recalcula las fases con el desfase de dos segundos. La simulación vuelve a quedar en ejecución.
- Un panel a la derecha muestra el tiempo simulado, el estado, el nivel, las estadísticas y los controles. La tecla `S` permite consultar el resumen en la terminal.

### Intensidad del tráfico

La simulación arranca en nivel **medio**. Los intervalos se expresan en segundos simulados y son parámetros de la red ficticia, sin calibración con datos reales.

| Tecla | Nivel | Avenida | Cada calle vertical |
| --- | --- | --- | --- |
| `1` | Bajo | 5 s | 8 s |
| `2` | Medio | 2,5 s | 4 s |
| `3` | Alto | 1,25 s | 2 s |

Al cambiar de nivel se recuperan las mismas posiciones iniciales y se programa la primera llegada de cada ruta desde el segundo cero. Si la simulación estaba en pausa, sigue pausada. Volver a pulsar la tecla del nivel activo conserva el escenario actual.

### Ciclo de los semáforos

El ciclo se repite cada 16 segundos. Los intervalos están expresados en tiempo local de cada cruce e incluyen el inicio de la fase hasta el comienzo de la siguiente.

| Intervalo (s) | Avenida | Calle vertical |
| --- | --- | --- |
| 0–5 | Verde | Rojo |
| 5–7 | Amarillo | Rojo |
| 7–8 | Rojo | Rojo |
| 8–13 | Rojo | Verde |
| 13–15 | Rojo | Amarillo |
| 15–16 | Rojo | Rojo |

### Estadísticas básicas

- **Completados.** Cada vehículo suma una vez cuando su parte trasera sale del área vial. El panel y la terminal muestran la avenida, las dos calles verticales y la suma de los tres recorridos. En la avenida, pasar las dos intersecciones es parte del recorrido y el conteo se hace al llegar al borde derecho del área vial.
- **Detenidos por acceso.** Se cuenta a los vehículos con alguna parte visible que se desplazaron como máximo `0,001 px` en la última actualización válida. Se incluye la espera por semáforo, por otro vehículo o por falta de espacio de salida. El frente debe estar en la línea de detención o antes. Para el segundo acceso de la avenida, la parte trasera también debe haber salido del primer cruce. La métrica mide la cantidad actual de vehículos detenidos. El tiempo promedio de espera se medirá en el tercer parcial.
- Durante la pausa se conservan los valores de la última actualización. `R` y el cambio a otro nivel ponen las estadísticas en cero.

### Panel y fuente

La ventana mide 1200 × 550 px. El panel ocupa los 300 px de la derecha y el área vial conserva sus 900 × 550 px y los mismos límites de salida. El panel muestra el tiempo simulado en segundos con un decimal.

El panel usa **Barlow Regular**, del proyecto Barlow de Jeremy Tribby y sus colaboradores, distribuida por Google Fonts con la **SIL Open Font License 1.1**. La fuente y su licencia se incluyen en `assets/fonts/`. [Barlow en Google Fonts](https://github.com/google/fonts/tree/main/ofl/barlow) · [Licencia incluida](assets/fonts/OFL.txt)

La fuente se carga desde `assets/fonts/Barlow-Regular.ttf`, relativo a la raíz del proyecto. Las tareas de VS Code, el proyecto de Code::Blocks y `compilar.bat` usan esa raíz como directorio de trabajo. Si falla la carga, la terminal muestra la ruta esperada y el simulador abre solo el área vial. `S` sigue disponible para consultar las estadísticas.

## Requisitos y descarga

- Windows de 64 bits compatible con MSYS2. [Entorno MSYS2 UCRT64](https://www.msys2.org/docs/environments/)
- MSYS2 UCRT64 con `g++` compatible con C++17 y SFML 3 del mismo entorno.
- Para trabajar desde un IDE, instala Visual Studio Code con la extensión **C/C++** de Microsoft o Code::Blocks. La terminal UCRT64 y `compilar.bat` se pueden usar directamente.

El equipo de desarrollo usa Windows 11 y ha comprobado g++ 16.2.0 (Rev7 de MSYS2) y SFML 3.1.0. Estas versiones identifican el entorno probado.

En la página del repositorio en GitHub, abre el menú **Code** y elige una opción.

- **Git.** Copia la URL HTTPS que muestra el menú y ejecuta `git clone` seguido de esa URL. [Guía para clonar](https://docs.github.com/en/repositories/creating-and-managing-repositories/cloning-a-repository)
- **Download ZIP.** Descarga el archivo y extrae la carpeta completa, incluida `assets/fonts/`. [Guía de descarga ZIP](https://docs.github.com/en/repositories/working-with-files/using-files/downloading-files-from-github)

## Instalar el compilador y SFML

1. Instala [MSYS2](https://www.msys2.org/) y abre **MSYS2 UCRT64** desde el menú Inicio.
2. Actualiza MSYS2 con `pacman -Syu`. Si la actualización pide cerrar la terminal, vuelve a abrir **MSYS2 UCRT64** y repite el comando. [Guía de actualización de MSYS2](https://www.msys2.org/docs/updating/)
3. Instala el compilador y SFML desde esa misma terminal.

   ```bash
   pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-sfml
   ```

   [Paquete GCC de UCRT64](https://packages.msys2.org/packages/mingw-w64-ucrt-x86_64-gcc) · [Paquete SFML de UCRT64](https://packages.msys2.org/packages/mingw-w64-ucrt-x86_64-sfml)

4. Comprueba con `command -v g++` que la ruta sea `/ucrt64/bin/g++`. Puedes consultar su versión con `g++ --version`.

La configuración incluida usa `C:\msys64\ucrt64`. Dentro de esa carpeta, `bin` contiene `g++.exe` y las DLL, `include` contiene los encabezados y `lib` contiene las bibliotecas de enlace.

## Compilar y ejecutar desde UCRT64

En la terminal **MSYS2 UCRT64**, entra en la carpeta que contiene `main.cpp` y ejecuta estos comandos en orden. Ejecuta el segundo cuando la compilación termine correctamente.

```bash
g++ -std=c++17 main.cpp -o Trafico.exe -lsfml-graphics -lsfml-window -lsfml-system
./Trafico.exe
```

La terminal UCRT64 ya incluye el directorio de las DLL en su `PATH`.

### Alternativa con `compilar.bat`

En el Símbolo del sistema (`cmd`), abre la carpeta del proyecto y ejecuta `compilar.bat`. El script genera `Trafico.exe` en la raíz y abre la simulación si la compilación termina correctamente. Agrega `C:\msys64\ucrt64\bin` al `PATH` durante la ejecución para cargar las DLL de MSYS2.

## Uso desde Visual Studio Code

1. Abre la carpeta del proyecto e instala la extensión **C/C++** de Microsoft.
2. Pulsa `Ctrl+Shift+B` para usar **Compilar Trafico**, la tarea de compilación predeterminada.
3. Para compilar y abrir la simulación con una sola acción, selecciona **Terminal → Ejecutar tarea → Ejecutar Trafico**. La tarea ejecuta primero **Compilar Trafico**. [Tareas de Visual Studio Code](https://code.visualstudio.com/docs/debugtest/tasks)

Las dos tareas agregan el directorio `bin` de UCRT64 al `PATH` y usan la raíz del proyecto como directorio de trabajo.

## Uso desde Code::Blocks

1. Cierra las instancias abiertas de Code::Blocks. Abre el **Símbolo del sistema** (`cmd`) y antepone las DLL de UCRT64 a su `PATH`.

   ```bat
   set "PATH=C:\msys64\ucrt64\bin;%PATH%"
   ```

   Desde esa misma consola, inicia `codeblocks.exe` con su ruta completa. Así Code::Blocks y el simulador heredan el `PATH` de la sesión. Las DLL se quedan en la instalación de MSYS2.
2. En **Settings → Compiler**, selecciona **GNU GCC Compiler**, el perfil que usa `Trafico.cbp`. En **Toolchain executables**, configura **Compiler’s installation directory** con `C:\msys64\ucrt64`. Usa `gcc.exe` como compilador de C y `g++.exe` como compilador de C++ y enlazador dinámico. Así se usa el mismo conjunto UCRT64 para el compilador, las bibliotecas y las DLL. [Manual de Code::Blocks](https://www.codeblocks.org/docs/manual_codeblocks_en.pdf#page=151)
3. Abre `Trafico.cbp` y elige **Debug** o **Release** en la lista de destinos. En **Project → Build options**, la configuración compartida del proyecto incluye `-std=c++17`, los encabezados de `C:\msys64\ucrt64\include` y la ruta `C:\msys64\ucrt64\lib` para enlazar `sfml-graphics`, `sfml-window` y `sfml-system`. Usa SFML del entorno UCRT64 con el compilador UCRT64.
4. Selecciona **Build → Build and run**. El ejecutable se genera en `bin/Debug/` o `bin/Release/`. En **Project → Properties → Build targets**, el directorio de trabajo de cada destino está configurado como `$(PROJECT_DIR)`, la carpeta que contiene `Trafico.cbp` y `assets/`. Si ejecutas el binario desde una terminal, ábrela en esa misma raíz.

Se comprobó la compilación y ejecución de Debug y Release con los parámetros de `Trafico.cbp` y `g++` de UCRT64. Queda pendiente ejecutar **Build and run** dentro de Code::Blocks y confirmar que el panel abre en ambos destinos.

### Si MSYS2 está instalado en otra carpeta

Sustituye `C:\msys64\ucrt64` por la ruta equivalente a `ucrt64` en tu equipo.

| Vía | Qué ajustar |
| --- | --- |
| UCRT64 | Abre **MSYS2 UCRT64** desde tu instalación. La terminal configura sus rutas al iniciar. |
| VS Code | En `.vscode/tasks.json`, cambia la ruta del compilador y el directorio `bin` de ambos `PATH`. En `.vscode/c_cpp_properties.json`, cambia `compilerPath` y la ruta de `include`. |
| Code::Blocks | Cambia la carpeta del compilador en **Toolchain executables**, las rutas `include` y `lib` en **Build options → Search directories** o en `Trafico.cbp`, y el directorio `bin` del `PATH` de la consola desde la que abres el IDE. |
| `compilar.bat` | Ajusta la variable `TRAFICO_UCRT64`. |

### Problemas frecuentes

- **Falta `SFML/Graphics.hpp`.** Comprueba que esté instalado `mingw-w64-ucrt-x86_64-sfml` y que uses el `g++` de UCRT64. Revisa que la ruta de `include` corresponda a esa instalación.
- **Faltan DLL al iniciar.** Ejecuta desde UCRT64 o antepone el `bin` de UCRT64 al `PATH` de la consola que lanza el IDE o el ejecutable. Si ya hay DLL de otra instalación junto al ejecutable, usa una carpeta de salida limpia.
- **Falta la fuente del panel.** Verifica que exista `assets/fonts/Barlow-Regular.ttf` y que el directorio de trabajo sea la raíz del proyecto. El simulador sigue disponible con el área vial y el resumen de `S`.

## Controles actuales

- `1`, `2` y `3` seleccionan tráfico bajo, medio y alto, respectivamente.
- `Espacio` alterna entre pausa y ejecución una vez por pulsación.
- `R` reinicia el nivel seleccionado y deja la simulación en ejecución.
- `S` imprime un resumen en la terminal por pulsación, incluso durante la pausa.
- `Esc` cierra la simulación.
- El botón de cierre de la ventana también termina el programa.

El título muestra `BAJO`, `MEDIO` o `ALTO` junto con el estado y los controles. Los vehículos, semáforos y llegadas usan el mismo tiempo simulado, con pasos de hasta 50 ms por fotograma. Durante la pausa, ese tiempo se mantiene fijo.

## Estructura de archivos

| Archivo | Contenido |
| --- | --- |
| `main.cpp` | Lógica secuencial, eventos y dibujo de la simulación. |
| `compilar.bat` | Compilación y ejecución con MSYS2 UCRT64 desde Windows. |
| `.vscode/tasks.json` | Tareas para compilar y ejecutar. |
| `.vscode/c_cpp_properties.json` | Configuración de IntelliSense para g++ y C++17. |
| `.gitignore` | Exclusiones de binarios, objetos, temporales y la carpeta `resultados/`. |
| `assets/fonts/Barlow-Regular.ttf` | Fuente del panel. |
| `assets/fonts/OFL.txt` | Licencia SIL Open Font License 1.1 de la fuente. |
| `README.md` | Instrucciones y estado del proyecto. |
| `Trafico.cbp` | Proyecto de Code::Blocks con destinos Debug y Release para MSYS2 UCRT64. |

UCRT64, VS Code y `compilar.bat` generan `Trafico.exe` en la raíz. Code::Blocks lo genera en `bin/Debug/` o `bin/Release/`. `.gitignore` excluye estos binarios, los objetos, el estado local de los IDE y las carpetas temporales de verificación.

## Simplificaciones y limitaciones actuales

- La red, el sentido de circulación y la velocidad de avance están definidos en el código. Cada vehículo sigue un recorrido fijo sin giros, adelantamientos ni cambios de carril.
- Si una entrada está saturada, la llegada espera hasta que haya espacio y el siguiente intervalo empieza con la incorporación efectiva. Esta simplificación limita las llegadas cuando falta espacio, pues se conserva una sola llegada pendiente durante la espera.
- El control de circulación usa fases fijas, separación entre vehículos del mismo recorrido y comprobaciones de espacio en cada cruce.
- El programa ejecuta una sola simulación secuencial con animación.

## Estado del segundo parcial

Las mejoras previstas están implementadas. Para la validación manual, ejecuta **Ejecutar Trafico**, comprueba la legibilidad del panel en una pantalla de 1366 × 768 y confirma que la pausa, el reinicio y el cambio de nivel se reflejan en el panel. Durante la pausa, compara los contadores con el resumen de `S` en la terminal.

## Plan del tercer parcial

1. Implementar semáforos adaptativos que ajusten sus tiempos según la cantidad de vehículos en espera. Evaluar el comportamiento del tráfico con semáforos fijos y adaptativos mediante la espera promedio, la longitud de las filas en número de vehículos y los vehículos que completan el recorrido.
2. Medir el rendimiento computacional al ejecutar el mismo conjunto de simulaciones independientes de forma secuencial y en paralelo con OpenMP. Cada simulación tendrá sus propios vehículos, semáforos, contadores y generador aleatorio.
3. Usar las mismas entradas, semillas y duración en las ejecuciones comparadas. Medir el procesamiento sin incluir la animación ni la exportación en el intervalo medido.
4. Exportar los resultados a CSV para analizarlos en Excel. Evaluar el efecto del control adaptativo y de la ejecución en paralelo a partir de los datos de cada escenario.
