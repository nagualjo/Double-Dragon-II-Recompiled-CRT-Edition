# Documentación bilingüe · inventario y prioridades

Referencia del trabajo de traducción. Reúne todos los documentos del
repositorio, su estado y el orden en que conviene traducirlos.

**Actualizado:** 22 de diciembre de 2026.

## Resumen

- **33 documentos** versionados: 32 Markdown y 1 DOCX.
- **15 Markdown pendientes** de traducción (≈19.100 palabras). La biblia
  narrativa ya está en Markdown; el DOCX se conserva como original editable.
- **6 documentos ya bilingües**, uno de ellos en dos archivos.
- **6 borradores locales** sin seguimiento, todos en español.

## Reglas

- **Referencia y narrativa.** El español conserva `documento.md`; el inglés usa
  `documento.en.md`. Ambos abren con
  `[Español](documento.md) | [English](documento.en.md)`.
- **Autoridad.** El español es la fuente de decisiones. La versión inglesa es
  referencia editorial: no crea una segunda autoridad para la continuidad
  narrativa.
- **Órdenes operativas.** No se traducen por ahora. Si se hace, van en el mismo
  archivo en dos secciones, para que no existan dos copias que puedan leerse
  por separado.
- **Registro.** Un commit por documento o tanda cerrada, con la línea de estado
  de este archivo actualizada en el mismo commit. `PROGRESS.md` recibe una
  entrada al cerrar una tanda completa.

## Prioridad alta · documentación pública y núcleo narrativo

| Documento | Palabras | Estado | Nota |
|---|---:|---|---|
| `docs/Personajes Especiales/README.md` | 1.127 | Pendiente | Enlazado desde la tabla MODS del README en ambos idiomas |
| `docs/story-routes.md` | 1.415 | Pendiente | Enlazado desde MODS y desde `character-select.md` |
| `docs/character-select.md` | 1.809 | Pendiente | Enlazado desde la documentación técnica del README |
| `docs/architecture.md` | 1.709 | Parcial | Inglés arriba y en H14–H15; el bloque central está en español |
| `docs/Personajes Especiales/ABOBO_IN_LOVE_GUION.md` | 1.925 | Pendiente | El texto de pantalla ya está en inglés; la explicación editorial no |
| `docs/Personajes Especiales/ABOBO_IN_LOVE_CONTINUIDAD.md` | 2.066 | Pendiente | Biblia y protocolo de continuidad de Abobo |
| `docs/Personajes Especiales/Double_Dragon_II_Biblia_Narrativa_v02.md` | 2.191 | Pendiente | Fuente narrativa de las seis campañas; convertida a Markdown desde el DOCX original |

## Prioridad media · producción y apoyo técnico

| Documento | Palabras | Estado | Nota |
|---|---:|---|---|
| `docs/guia-modificacion-sprites.md` | 608 | Pendiente | Método para clonar y modificar poses y paletas |
| `docs/story-intro-research.md` | 1.534 | Pendiente | Investigación sobre pantallas de introducción |
| `docs/Personajes Especiales/GUIA_ILUSTRACIONES_INTRO.md` | 1.015 | Pendiente | Guía práctica de dibujo, reducción y verificación |
| `docs/Personajes Especiales/ABOBO_IN_LOVE_DIRECCION_GRAFICA.md` | 1.307 | Pendiente | Dirección gráfica de Abobo in Love |
| `docs/Personajes Especiales/DIRECCION_GRAFICA_CAMPANAS.md` | 441 | Pendiente | Dirección gráfica de las seis campañas |
| `docs/Personajes Especiales/ABOBO_IN_LOVE_MARIAN.md` | 471 | Pendiente | Diseño y trasfondo de Marian |
| `docs/Personajes Especiales/ABOBO_IN_LOVE_EVOLUCION.md` | 359 | Pendiente | Evolución visual de Marian y Abobo |
| `docs/Personajes Especiales/PROMPT_MAESTRO_CARTELAS_NES.md` | 2.239 | Excluido | Orden operativa; si se traduce, en el mismo archivo |

## Prioridad baja · interno, investigación e histórico

| Documento | Palabras | Estado | Nota |
|---|---:|---|---|
| `docs/character-select-research.md` | 1.122 | Pendiente | Investigación y plan histórico del selector |
| `AGENTS.md` | 689 | Excluido | Orden operativa para agentes |
| `PROGRESS.md` | 4.590 | Excluido | Interno y cambiante; se desactualiza rápido |
| `packaging/RELEASE_NOTES_v2.5.md` | — | Excluido | Notas históricas; español principal y resumen inglés corto |
| `packaging/RELEASE_NOTES_v2.3.md` | — | Excluido | Bilingüe, pero la sección española es más corta |
| `packaging/RELEASE_NOTES_v2.4.md` | — | Excluido | Bilingüe; datos ya superados |
| `packaging/RELEASE_NOTES.md` | — | Excluido | Página general antigua, mayormente inglesa |

## Ya bilingües

| Documento | Formato |
|---|---|
| `README.md` | Dos secciones en un archivo |
| `docs/combat-visual-audit.md` + `docs/combat-visual-audit.en.md` | Dos archivos, commit `e94be6f` |
| `docs/fixed-controls.md` | Dos secciones en un archivo |
| `packaging/RELEASE_NOTES_v2.6.md` | Dos secciones en un archivo |
| `packaging/windows/README.txt` | Dos secciones en un archivo |
| `packaging/linux/README-Linux.txt` | Dos secciones en un archivo |

## Solo en inglés

No necesitan traducción al inglés. Si se busca paridad total, habría que
traducirlos al español.

| Documento | Palabras |
|---|---:|
| `docs/level-select.md` | 555 |
| `assets/shaders/README.md` | — |
| `MIGRATION_PROGRESS.md` | 753 |

## README antiguos

`README.en.md` y `README.es.md` son versiones anteriores del README. El
mantenido es `README.md`, bilingüe. No son candidatos a traducción: hay que
decidir si se actualizan o se retiran. Pendiente ya anotado en
`PROGRESS.md`, en «Recuperación y pendientes».

## Borradores locales sin seguimiento

Material de trabajo, todo en español. No hace falta traducirlo mientras siga
sin versionarse.

| Documento | Contenido |
|---|---|
| `assets/story/abobo-in-love/transitions/love-is-in-the-air/README.md` | Aprobados de la transición M2 → M3 |
| `assets/story/abobo-in-love/transitions/love-is-in-the-air-referencia/README.md` | Referencia del plano 3 |
| `work/Abobo-in-Love-Paquete-IA/Abobo-Guia-IA/LEEME.md` | Paquete para IA externa |
| `work/.../LOVE_IS_IN_THE_AIR_EXTRACTO.md` | Extracto de continuidad |
| `work/.../LOVE_IS_IN_THE_AIR_STORYBOARD.md` | Storyboard |
| `work/Abobo-in-Love-Paquete-IA/plano-03/ficha-plano-03.md` | Ficha del plano 3 |

El paquete de `work/` duplica documentos narrativos ya versionados; los
duplicados no se traducen. `release/` contiene artefactos de compilación y queda
fuera.

## Orden de trabajo

1. **Cerrar la documentación pública:** `Personajes Especiales/README.md`,
   `story-routes.md`, `character-select.md` y `architecture.md`.
2. **Núcleo narrativo de Abobo:** `GUION`, `CONTINUIDAD` y la biblia narrativa.
3. **Producción:** `GUIA_ILUSTRACIONES_INTRO`, las dos direcciones gráficas,
   `MARIAN` y `EVOLUCION`.
4. **Soporte:** `guia-modificacion-sprites.md`, `story-intro-research.md` y
   `character-select-research.md`.
5. **Limpieza:** decidir qué hacer con `README.en.md` y `README.es.md`.
