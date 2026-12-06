# VexaStudio — compilación y distribución

El proyecto conserva la base de código y las licencias originales de Godot
3.0.5. VexaStudio mantiene esa versión del motor y añade compatibilidad de
compilación con MSVC moderno. La fuente del logotipo se conserva en
`branding/VexaStudio-original.webp`; las versiones PNG e ICO se generan desde
esa misma imagen para su uso en el splash, los iconos y la ventana **Acerca
de** del editor.

## Compilación de Windows x64

El workflow `.github/workflows/windows-build.yml` compila el editor para
Windows x64 con MSVC, ejecuta las pruebas de humo y prepara el ZIP portable:

`VexaStudio-Windows-x64-Portable`

La receta fija Python 2.7.18, pip 20.3.4, setuptools 44.1.1, wheel 0.34.2 y
SCons 3.1.2, que mantienen compatibilidad con el sistema de compilación de esta
versión antigua del motor. Como GitHub Actions ya no ofrece Python 2.7 en su
imagen Windows, el workflow descarga el instalador oficial de Python y comprueba
su SHA-256 antes de instalarlo. El compilador se selecciona desde la imagen
`windows-2022` de GitHub Actions. Con el Developer Command Prompt activo, el
`SConstruct` selecciona explícitamente los componentes MSVC de SCons para que
la presencia de MinGW en `PATH` no cambie de compilador.

El ZIP y el ejecutable se adjuntan en la sección **Artifacts** si el
empaquetado llega a completarse; la subida se intenta incluso si falla una
prueba, pero el job conserva el estado fallido. El ZIP contiene
`VexaStudio.exe`, `README.md`, el recurso PNG de la marca y el complemento
`addons/vexastudio_terrain` para usar el pincel Terrain3D en proyectos. El
nombre esperado del binario de compilación es
`VexaStudio.windows.opt.tools.64.exe`.

El job ejecuta `tests/vexastudio/smoke.gd` sin ventana para comprobar las
clases nativas, la generación y esculpido de terreno, los cambios de malla y
la persistencia de escenas. También carga los complementos de prueba en el
editor y comprueba la importación GLB exportada con Blender 3.0.1. Después de
crear el ZIP, repite el smoke sin ventana con el ejecutable desde la carpeta
extraída y verifica que el paquete incluya los archivos requeridos.

La compilación local requiere Python 2.7.18, las versiones de SCons indicadas
arriba y el entorno de compilación x64 de Visual Studio 2022. Desde ese entorno
de desarrollo, ejecutar. La compilación queda en un solo job para evitar la
condición de carrera observada entre la generación de cabeceras del splash y
los archivos C++:

```bat
python -m pip install pip==20.3.4 setuptools==44.1.1 wheel==0.34.2
python -m pip install scons==3.1.2
scons platform=windows target=release_debug tools=yes verbose=yes progress=no
```

La configuración CI fija las versiones principales del toolchain y valida el
ejecutable, las clases nativas y el ZIP; GitHub puede actualizar los
componentes menores de la imagen hospedada `windows-2022` con el tiempo.
