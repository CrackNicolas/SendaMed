// Modo recepcion: pacientes, turnos y listados
#ifndef RECEPTION_H
#define RECEPTION_H

#include "session/session.h"

void Registrar_paciente(const Sesion &sesion);
void Registrar_turno();
void Listado_por_obra_social();

#endif
