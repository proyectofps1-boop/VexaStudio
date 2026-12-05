# VexaStudio — base de compilación

Esta primera etapa incorpora el árbol fuente de Godot 3.0.5 proporcionado para
VexaStudio, conservando sus archivos de licencia y la estructura original. El
logotipo entregado se guarda sin modificaciones en `branding/VexaStudio.png`.
Se añadieron dos ajustes acotados para MSVC moderno: selección explícita de las
herramientas SCons y uso de las funciones estándar `log2f`/`exp2f` en lugar de
redefinirlas cuando el compilador ya las proporciona.

## Compilación de Windows x64

El workflow `.github/workflows/windows-build.yml` compila el editor para
Windows x64 con MSVC y publica el ejecutable como artefacto de GitHub Actions:

`VexaStudio-Godot-3.0.5-Windows-x64`

La receta fija Python 2.7.18, pip 20.3.4, setuptools 44.1.1, wheel 0.34.2 y
SCons 3.1.2, que mantienen compatibilidad con el sistema de compilación de esta
versión antigua del motor. Como GitHub Actions ya no ofrece Python 2.7 en su
imagen Windows, el workflow descarga el instalador oficial de Python y comprueba
su SHA-256 antes de instalarlo. El compilador se selecciona desde la imagen
`windows-2022` de GitHub Actions. Con el Developer Command Prompt activo, el
`SConstruct` selecciona explícitamente los componentes MSVC de SCons para que
la presencia de MinGW en `PATH` no cambie de compilador.

Al finalizar una ejecución correcta, el artefacto se descarga desde la sección
**Artifacts** del resumen del workflow. El nombre esperado del binario es
`godot.windows.opt.tools.64.exe`.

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

La configuración CI fija las versiones principales del toolchain y valida que
se genere el ejecutable; GitHub puede actualizar los componentes menores de la
imagen hospedada `windows-2022` con el tiempo.
