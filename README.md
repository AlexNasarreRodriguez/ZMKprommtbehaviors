# ZMK PROMMT Behaviors (Módulo externo)

Librería externa (módulo de Zephyr/ZMK) para implementar behaviors personalizados de ZMK como dependencia reutilizable en tus builds/keymaps.

## Estructura

- `zephyr/module.yml`: metadatos del módulo para el build de Zephyr/ZMK.
- `CMakeLists.txt`: añade los sources del comportamiento al target `app` cuando se habilitan por Kconfig.
- `Kconfig`: opciones para habilitar behaviors.
- `dts/bindings/behaviors/`: bindings Devicetree para los behaviors.
- `src/behaviors/`: implementación C de los drivers de behaviors.
- `include/`: cabeceras públicas del módulo (si las necesitas en el futuro).
- `.gitignore`: ignora artefactos de build.
- `LICENSE`: licencia del proyecto.

Incluye behaviors de ejemplo:
- `prommt,behavior-skeleton` (sin parámetros), útil como plantilla mínima.
- `prommt,behavior-pseudo-example` (1 parámetro) con comentarios extensos para aprender.

## Árbol del proyecto

```text
ZMKprommtbehaviors/
├─ zephyr/
│  └─ module.yml                 # Declara el módulo a Zephyr/ZMK
├─ dts/
│  └─ bindings/
│     └─ behaviors/
│        └─ prommt,behavior-skeleton.yaml  # Binding DTS del behavior de ejemplo
├─ src/
│  └─ behaviors/
│     └─ behavior_skeleton.c     # Driver C del behavior (press/release)
├─ include/
│  └─ .gitkeep                   # Marcador, añade aquí headers si luego los necesitas
├─ CMakeLists.txt                # Añade sources al target `app` según Kconfig
├─ Kconfig                       # Flags para habilitar behaviors del módulo
├─ .gitignore                    # Exclusiones de control de versiones
├─ LICENSE                       # MIT
└─ README.md                     # Esta guía
```

## ¿Para qué sirve cada archivo/directorio?

- `zephyr/module.yml`
  - __name__: nombre del módulo siguiendo la convención ZMK (`zmk-<type>-<desc>`; aquí `zmk-behaviors-prommt`).
  - __build.depends__: declara dependencia de `zmk` para resolver includes/DT.
  - __build.cmake__: carpeta con `CMakeLists.txt` del módulo (aquí raíz `.`).
  - __build.kconfig__: ruta a `Kconfig` del módulo.
  - __build.settings.dts_root__: añade `dts/` al path de bindings para que Zephyr encuentre `prommt,behavior-skeleton.yaml`.

- `Kconfig`
  - Define `CONFIG_ZMK_BEHAVIOR_PROMMT_SKELETON` para activar el source `behavior_skeleton.c`.
  - Añade aquí nuevas opciones por cada behavior que implementes.

- `CMakeLists.txt`
  - Usa `target_sources_ifdef(CONFIG_...) app PRIVATE ...` para añadir las fuentes al binario de ZMK.
  - Importa `include/` si más adelante expones cabeceras públicas.

- `dts/bindings/behaviors/prommt,behavior-skeleton.yaml`
  - Declara `compatible = "prommt,behavior-skeleton"` y `include: zero_param.yaml` (sin parámetros de binding).
  - Al estar bajo `dts_root`, Zephyr/ZMK registra este binding para tu build.

- `src/behaviors/behavior_skeleton.c`
  - Define `DT_DRV_COMPAT prommt_behavior_skeleton` (derivado del `compatible`).
  - Implementa `binding_pressed` y `binding_released` devolviendo `ZMK_BEHAVIOR_OPAQUE`.
  - Registra la instancia con `BEHAVIOR_DT_INST_DEFINE` y `DT_INST_FOREACH_STATUS_OKAY`.

- `include/`
  - Carpeta para headers compartidos entre múltiples fuentes o expuestos a otros módulos.

- `.gitignore`, `LICENSE`
  - Mantenimiento del repo.

## Requisitos

- ZMK (última versión principal) y toolchain de Zephyr válidos.
- Añadir este repo como módulo externo al build. Opciones:
  - Variable de entorno: `ZEPHYR_EXTRA_MODULES="<ruta/a/este/repo>"`
  - Manifest de `west` en tu repo de keymap/config (añadiendo este módulo).

## Integración (local)

1) Clona este repo y tu repo de configuración ZMK (keymap) en el mismo workspace.

2) Exporta el módulo al compilar:

```bash
# PowerShell/CMD ajusta rutas según tu entorno
set ZEPHYR_EXTRA_MODULES=d:\Proyectos\ZMKprommtbehaviors
west build -s zmk/app -b <tu_board> -- -DZMK_CONFIG="<ruta a tu config>"
```

3) Habilita el behavior ejemplo en tu `prj.conf` o `app.overlay` vía Kconfig:

```conf
CONFIG_ZMK_BEHAVIOR_PROMMT_SKELETON=y
```

4) Declara el nodo del behavior en Devicetree (por ejemplo en tu `keymap.overlay` o `.dtsi` de teclado):

```dts
/ {
    behaviors {
        skel: prommt_skeleton {
            compatible = "prommt,behavior-skeleton";
            label = "SKEL"; // opcional
        };
    };
};
```

5) Usa el binding en tu keymap:

```dts
keymap {
    compatible = "zmk,keymap";

    default_layer {
        bindings = <
            &skel       // activará logs en press/release
        >;
    };
};
```

## Estructura para nuevos behaviors

1) Crea un binding en `dts/bindings/behaviors/<vendor>,behavior-<nombre>.yaml`.
2) Implementa el driver en `src/behaviors/behavior_<nombre>.c`:
   - Define `DT_DRV_COMPAT <vendor>_behavior_<nombre>`.
   - Implementa `binding_pressed` y `binding_released`.
   - Registra la instancia con `BEHAVIOR_DT_INST_DEFINE` y `DT_INST_FOREACH_STATUS_OKAY`.
3) Añade un flag en `Kconfig` (por ejemplo `CONFIG_ZMK_BEHAVIOR_PROMMT_<NOMBRE>`).
4) En `CMakeLists.txt`, usa `target_sources_ifdef(CONFIG_ZMK_BEHAVIOR_PROMMT_<NOMBRE> ...)` para añadir el `.c`.

## ¿Qué es un archivo .h (header) en C?

- Un `.h` declara la "interfaz" (funciones, tipos, constantes) para que otros `.c` puedan usarla con `#include`.
- La lógica/implementación suele ir en el `.c` correspondiente.
- ¿Necesitas un `.h` por behavior? No es obligatorio.
  - Crea un `.h` si quieres exponer utilidades de tu behavior a otros archivos o módulos (ej. `include/prommt/behavior_pseudo_example.h`).
  - Si el behavior solo se usa internamente y no expone API, puedes no crear `.h`.

## Checklist rápido: cómo crear un behavior nuevo

1) DTS Binding: `dts/bindings/behaviors/<vendor>,behavior-<nombre>.yaml`
   - `compatible: "<vendor>,behavior-<nombre>"`
   - `include: zero_param.yaml | one_param.yaml | two_param.yaml` según parámetros.
2) Driver C: `src/behaviors/behavior_<nombre>.c`
   - `#define DT_DRV_COMPAT <vendor>_behavior_<nombre>`
   - Implementa `binding_pressed` y `binding_released`.
   - Cierra con `BEHAVIOR_DT_INST_DEFINE` + `DT_INST_FOREACH_STATUS_OKAY(...)`.
3) Kconfig: añade `config ZMK_BEHAVIOR_PROMMT_<NOMBRE>` (bool) en `Kconfig`.
4) CMake: añade `target_sources_ifdef(CONFIG_ZMK_BEHAVIOR_PROMMT_<NOMBRE> app PRIVATE src/behaviors/behavior_<nombre>.c)`.
5) En tu repo de keymap/config:
   - Activa el flag en `prj.conf` (por ejemplo `CONFIG_ZMK_BEHAVIOR_PROMMT_<NOMBRE>=y`).
   - Define el nodo en `/behaviors` de tu overlay con el `compatible` correcto.
   - Usa el alias (p. ej. `&<alias>`) en los `bindings` del keymap, pasando parámetros si el binding los define.

## Ejemplo completo: pseudo behavior con 1 parámetro

- Binding: `dts/bindings/behaviors/prommt,behavior-pseudo-example.yaml`
  - `compatible = "prommt,behavior-pseudo-example"`
  - `include: one_param.yaml` (expone `binding-cells = <param1>`) 

- Driver: `src/behaviors/behavior_pseudo_example.c`
  - Lee `binding->param1` en `binding_pressed/released` y hace `LOG_INF(...)`.
  - Devuelve `ZMK_BEHAVIOR_OPAQUE` para consumir el evento.

- Header opcional: `include/prommt/behavior_pseudo_example.h`
  - Expone `prommt_pseudo_name()` como ejemplo de API.

- Habilitar en tu keymap/config (`prj.conf`):
```conf
CONFIG_ZMK_BEHAVIOR_PROMMT_PSEUDO_EXAMPLE=y
```

- Declarar el nodo del behavior en tu overlay (por ejemplo `app.overlay`):
```dts
/ {
    behaviors {
        pseudo: prommt_pseudo_example {
            compatible = "prommt,behavior-pseudo-example";
            label = "PSEUDO"; // opcional
        };
    };
};
```

- Usarlo en el keymap pasando 1 parámetro (por ejemplo `42`):
```dts
keymap {
    compatible = "zmk,keymap";

    default_layer {
        bindings = <
            &pseudo 42    // param1 = 42; verás logs en press/release
        >;
    };
};
```

## Licencia

MIT, ver `LICENSE`.

## Referencias

- ZMK Docs: New Behavior, Module Creation, Behaviors config.
- Código fuente ZMK: `app/src/behaviors/`, `app/dts/bindings/behaviors/`.
