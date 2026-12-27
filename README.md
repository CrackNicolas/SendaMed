# 🏥 Sistema Hospitalario

Aplicación de consola para Windows, escrita en C++, que gestiona médicos, pacientes, turnos y obras sociales.

Es un proyecto propio que luego fue reorganizado en módulos, con una interfaz renovada y errores corregidos.

## Funcionalidades

**Consultorio** (con inicio de sesión del médico)
- Lista de espera de turnos por fecha y ficha de cada paciente
- Registro y consulta de la evolución de los pacientes

**Recepción** (con inicio de sesión del empleado)
- Registro de pacientes
- Registro de turnos según los días de atención del médico
- Listado de atenciones por obra social y especialidad

**Administración**
- Alta de médicos, usuarios de recepción y obras sociales
- Liquidación de médicos según los turnos registrados
- Empleado con más pacientes registrados

## Características

- Menús y pantallas que se adaptan al tamaño de la ventana
- Navegación con el teclado
- Validación de datos y contraseñas ocultas al escribir
- Persistencia en archivos binarios (`.dat`), sin base de datos

## Requisitos

- Windows
- Compilador `g++` (MinGW-w64), por ejemplo:

```
winget install BrechtSanders.WinLibs.POSIX.UCRT
```

## Compilación y ejecución

Desde la carpeta del proyecto:

```
.\src\compile.bat
.\Hospital_modular.exe
```

Los archivos `.dat` se guardan en la misma carpeta que el ejecutable.

## Controles

| Tecla | Acción |
|---|---|
| Flechas | Moverse o desplazar el texto |
| Enter | Aceptar |
| Esc | Volver o cancelar |

## Primeros pasos

1. En **Administración**, registrar una obra social, un médico y un usuario de recepción.
2. En **Recepción**, iniciar sesión, registrar un paciente y darle un turno.
3. En **Consultorio**, iniciar sesión y revisar la lista de espera.

## Estructura

```
src/
├── main.cpp           Punto de entrada
├── data/              Estructuras y acceso a archivos
├── ui/                Interfaz y menús
├── session/           Inicio de sesión
├── office/            Consultorio
├── reception/         Recepción
├── administration/    Administración
└── utils/             Validaciones y fechas
```

## Alcance y consideraciones

Este sistema fue diseñado como una aplicación de escritorio local de uso individual, enfocada en la arquitectura modular y la persistencia binaria en C++. Por este motivo, no está pensado para entornos de producción con datos sensibles:

- **Seguridad:** las credenciales se almacenan en texto plano en los archivos `.dat` locales y el módulo de Administración no requiere autenticación.
- **Concurrencia:** no implementa bloqueo de archivos ni soporte multiusuario simultáneo.
- **Reglas de negocio:** la agenda de turnos no incluye un calendario de feriados.

## Licencia

Este proyecto está bajo la licencia MIT. Consulta el archivo [LICENSE](LICENSE) para más detalles.