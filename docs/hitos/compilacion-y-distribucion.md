# Compilación y distribución

[Índice de hitos](README.md)

El primer DD2Recomp preparó un ZIP para Windows y un AppImage para Linux. CRT Edition conservó el objetivo de compilación `dd2recomp` y dio al ejecutable de Windows el nombre `Double Dragon II CRT.exe`. A partir de v2.2, el paquete empezó a llevar junto al ejecutable el catálogo que activa los mods compilados. [Primer flujo de paquetes `abf4da1`](https://github.com/gabbycat4/DD2Recomp/commit/abf4da1) · [Preparación de CRT Edition `d292636`](https://github.com/nagualjo/Double-Dragon-II-Recompiled-CRT-Edition/commit/d292636) · [Entrega de Ataques fijos `288e6c8`](https://github.com/nagualjo/Double-Dragon-II-Recompiled-CRT-Edition/commit/288e6c8).

## Tres decisiones que condicionan el paquete

| Punto | Solución | Por qué importa |
| --- | --- | --- |
| Identidad del cartucho | La compilación requiere USA Rev 1. El flujo de CI reconstruye su entrada temporal desde los secretos del repositorio y comprueba la huella del contenido tras la cabecera iNES. | La cabecera puede variar según el volcado. La comprobación del contenido asegura que las pruebas y los puntos de enganche se ejecutan sobre la revisión prevista. En Windows se pasó de variables de entorno a un archivo temporal porque una de las partes superaba el límite de longitud. [Corrección `1d1af6c`](https://github.com/gabbycat4/DD2Recomp/commit/1d1af6ccc6693cc8c8c76ce7bda050b918544a6a) · [Verificación de entrada](../../tools/release/restore_rom.py). |
| Ejecutable y catálogo | CMake enlaza los plugins en el host. El paquete distribuye los manifiestos versionados en `mods/packages`, junto con el binario, las bibliotecas, los recursos y las licencias. | El manifiesto selecciona y configura un plugin ya compilado. Para verificar una entrega conviene arrancar el ZIP extraído, porque una carpeta de compilación puede aportar dependencias que falten en el paquete. [Arquitectura](../architecture.md) · [Regresión sobre el ZIP de v2.2](../../PROGRESS.md#reproducción-del-checkpoint-anterior-de-v22). |
| Perfil y datos del jugador | Windows usa una carpeta portable. El `AppRun` de Linux prepara una carpeta escribible para el ejecutable y fusiona los manifiestos incluidos con el catálogo que ya existe allí. | El AppImage es de solo lectura y el host guarda preferencias, la ubicación de la ROM y partidas cerca del binario. En una actualización, `AppRun` conserva `state.toml` y los perfiles del jugador. El flujo comprueba que el paquete final esté libre de archivos `.nes`. [AppRun](../../packaging/linux/AppRun) · [Flujo de empaquetado](../../.github/workflows/release.yml). |

## Qué llegó a verificarse

| Entrega | Evidencia |
| --- | --- |
| Primera versión de DD2Recomp · `v1.0.0` | El historial conserva el flujo de ZIP y AppImage. Es la base heredada por CRT Edition. [Etiqueta en el historial original](https://github.com/gabbycat4/DD2Recomp/tree/3e1180c). |
| Windows v2.2–v2.4 | Las notas del flujo distinguen las publicaciones solo para Windows. En v2.2 se probó la extracción limpia de un ZIP con `PATH` limitado al sistema. Las notas de v2.3 y v2.4 describen sus entregas y los mods incluidos. [Prueba de v2.2](../../PROGRESS.md#producto-y-decisiones-de-v22) · [v2.3](../../packaging/RELEASE_NOTES_v2.3.md) · [v2.4](../../packaging/RELEASE_NOTES_v2.4.md). |
| Linux en CRT Edition | El flujo mantiene la generación del AppImage y el entregable de v2.2 registra una comprobación de sintaxis de `AppRun`. El README identifica Windows x64 como la plataforma con compilación y ejecución validadas para este port. [Estado de plataformas](../../README.md#estado-de-las-plataformas). |
| Widescreen Preview 1 · `widescreen-preview-1` | El ZIP de Windows se creó en un directorio temporal con un perfil de estreno. El empaquetador modifica las copias de los manifiestos para que Widescreen sea el único mod activo y Billy sea la selección de P1. `config.ini` fija pantalla completa sin bordes y CRT Fast. El script comprueba la integridad del ZIP y escribe su SHA-256. [Empaquetador](../../tools/release/package_widescreen_preview.py) · [Configuración](../../packaging/windows/widescreen-preview.ini) · [Notas de estreno](../../packaging/RELEASE_NOTES_WIDESCREEN_PREVIEW_1.md). |

Antes de identificar otro archivo como publicación, registra el commit de origen, la huella del artefacto y la prueba desde una extracción limpia. En Widescreen, el perfil de Preview 1 se sigue usando también en algunas compilaciones de prueba locales. El [registro de verificación](../widescreen-maestro.md#verificación-de-preview-1) identifica qué resultados corresponden al ejecutable publicado.
