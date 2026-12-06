# VexaStudio

VexaStudio es una edición de Godot 3.0.5 para Windows x64. La distribución
portable no requiere instalador: descomprime el ZIP y ejecuta
`VexaStudio.exe`.

## Herramientas incluidas

- `Terrain3D` genera una malla desde una textura de altura en escala de grises,
  con tamaño, resolución, altura y colisión configurables. El complemento
  `addons/vexastudio_terrain` añade un pincel de un clic para elevar o bajar el
  terreno, con radio y fuerza configurables y deshacer/rehacer. Copia esa
  carpeta a `addons/` de tu proyecto y actívala en **Proyecto > Ajustes del
  proyecto > Plugins**. El pincel requiere una textura de altura legible; aún
  no ofrece trazos continuos ni una vista previa del radio. Los cambios se
  guardan en una nueva textura embebida en la escena; el archivo de imagen
  original no se sobrescribe.
- `Environment3D` aplica un ciclo día/noche, iluminación ambiental y niebla;
  puede animar la hora y controlar una luz direccional asignada.
- `PlayerInterface` muestra barras de vida y energía, munición y punto de mira;
  sus valores se pueden actualizar desde GDScript o C++.
- `PerformanceProfile` limita los FPS a 30, 60 o sin límite. No cambia la
  calidad gráfica del proyecto y restaura el límite anterior al salir del
  árbol de escenas.
- `VexaDiagnostics` muestra FPS, memoria, objetos activos y objetos dibujados
  durante la ejecución; no altera la interfaz del editor.

El editor selecciona español cuando el idioma del sistema no coincide con otra
traducción disponible. Las preferencias de idioma siguen siendo configurables.
La traducción del catálogo está en español; se conservan nombres de API,
términos técnicos y algunas etiquetas que coinciden en ambos idiomas.
El logotipo oficial de VexaStudio también aparece en la ventana **Acerca de**.

## Blender 3.0

Para transferir escenas desde Blender 3.0, expórtalas como glTF 2.0 (`.glb` o
`.gltf`) y ábrelas en el importador del editor. La prueba de CI exportó una
escena de prueba con Blender 3.0.1 e importó el GLB como escena en Godot 3.0.5.
Godot no importa archivos `.blend` directamente; esa prueba no valida todos los
materiales, modificadores ni escenas de Blender.

## Desarrollo

La receta de compilación y los requisitos de Windows x64 están en
[`VEXASTUDIO_BUILD.md`](VEXASTUDIO_BUILD.md). El proyecto de pruebas de las
clases nativas está en `tests/vexastudio`. El ZIP portable incluye el
complemento Terrain3D en `addons/vexastudio_terrain`.
