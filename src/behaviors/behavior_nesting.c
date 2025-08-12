/*
 * SPDX-License-Identifier: MIT
 */

#define DT_DRV_COMPAT prommt_behavior_nesting

#include <zephyr/device.h>
#include <drivers/behavior.h>
#include <zephyr/logging/log.h>

#include <zmk/behavior.h>

LOG_MODULE_DECLARE(zmk, CONFIG_ZMK_LOG_LEVEL);

/*
 * Núcleo genérico de anidación.
 * Nota: Versión inicial sin emisión de caracteres.
 * - Mantiene un nivel global de anidación protegido por clamp.
 * - En siguientes iteraciones, un subsistema desacoplado decidirá qué emitir
 *   (indentación, bullets, etc.) según la acción.
 */

/* Nivel actual (global al módulo) y límites básicos */
static int nesting_level = 0;
static int nesting_max_level_default = 8; /* Valor por defecto si no se obtiene de DT */

/* Helpers seguros */
static inline int clampi(int v, int lo, int hi) {
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}

/*
 * Futuro: leer configuración por instancia desde DT (indent-unit, bullet, max-level, ...)
 * Para ello, se podría registrar data/config en BEHAVIOR_DT_INST_DEFINE y
 * acceder a ellas a través del device asociado a la binding. Esta versión
 * mantiene la lógica mínima y no depende de campos internos de binding.
 */

static int on_keymap_binding_pressed(struct zmk_behavior_binding *binding,
                                     struct zmk_behavior_binding_event event) {
    ARG_UNUSED(binding);

    /* Acción genérica: por ahora, tratamos cualquier pulsación como SIBLING seguro.
     * La decodificación del parámetro (OPEN/SIBLING/CLOSE/RESET) se añadirá en
     * la siguiente iteración junto con el subsistema de salida.
     */

    /* No modifica el nivel; solo registra el estado actual */
    LOG_DBG("nest: pressed pos=%d level=%d", event.position, nesting_level);
    return ZMK_BEHAVIOR_OPAQUE;
}

static int on_keymap_binding_released(struct zmk_behavior_binding *binding,
                                      struct zmk_behavior_binding_event event) {
    ARG_UNUSED(binding);

    /* Ejemplo de operaciones robustas de nivel (comentadas hasta decodificar acción):
     * - OPEN:  nesting_level = clampi(nesting_level + 1, 0, max);
     * - SIBLING: no cambia nesting_level
     * - CLOSE: nesting_level = clampi(nesting_level - 1, 0, max);
     * - RESET: nesting_level = 0;
     */

    /* Mantener clamp preventivo, por si otros módulos ajustan este valor. */
    nesting_level = clampi(nesting_level, 0, nesting_max_level_default);

    LOG_DBG("nest: released pos=%d level=%d", event.position, nesting_level);
    return ZMK_BEHAVIOR_OPAQUE;
}

static const struct behavior_driver_api behavior_nesting_driver_api = {
    .binding_pressed = on_keymap_binding_pressed,
    .binding_released = on_keymap_binding_released,
};

/*
 * Instanciación del behavior desde DT. De momento no registramos config/data
 * personalizados (se pasarán como NULL). En la versión completa, se mapearán las
 * propiedades de DT a una estructura config y un estado por instancia.
 */
#define PROMMT_NESTING_INST(n) \
    BEHAVIOR_DT_INST_DEFINE(n, NULL, NULL, NULL, NULL, \
                            POST_KERNEL, CONFIG_KERNEL_INIT_PRIORITY_DEFAULT, \
                            &behavior_nesting_driver_api);

DT_INST_FOREACH_STATUS_OKAY(PROMMT_NESTING_INST)
