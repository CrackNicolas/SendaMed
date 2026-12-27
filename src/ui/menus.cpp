#include "ui/menus.h"
#include <string>
#include <vector>
#include "administration/administration.h"
#include "office/office.h"
#include "reception/reception.h"
#include "session/session.h"
#include "ui/ui.h"

using std::string;
using std::vector;

namespace {

bool Con_sesion(const Sesion &sesion) {
	if (!sesion.activa) Aviso("SESION REQUERIDA", "Primero inicie sesion.", ERROR_);
	return sesion.activa;
}
void Cerrar_sesion(Sesion &sesion) {
	if (!Con_sesion(sesion)) return;
	Pantalla p("CERRAR SESION");
	bool si;
	if (p.Confirmar("Seguro que desea cerrar la sesion?", si) && si) sesion = Sesion();
}
string Estado(const Sesion &sesion) {
	return sesion.activa ? "Sesion: " + sesion.nombre : "Sin sesion iniciada";
}

void Menu_consultorio(Sesion &sesion) {
	const vector<string> opciones = {"Iniciar sesion", "Ver lista de espera de turnos",
		"Evolucion de pacientes", "Cerrar sesion"};
	int i = 0;
	while ((i = Menu("MODO CONSULTORIO", opciones, i, Estado(sesion))) >= 0) {
		if (i == 0) {
			if (sesion.activa) Aviso("SESION", "Ya inicio sesion.");
			else Iniciar_sesion_medico(sesion);
		} else if (i == 3) Cerrar_sesion(sesion);
		else if (Con_sesion(sesion)) {
			if (i == 1) Ver_turnos(sesion);
			else Evolucion_de_paciente();
		}
	}
}
void Menu_recepcion(Sesion &sesion) {
	const vector<string> opciones = {"Iniciar sesion", "Registrar pacientes", "Registrar turnos",
		"Listado de atenciones por obra social y medico", "Cerrar sesion"};
	int i = 0;
	while ((i = Menu("MODO RECEPCION", opciones, i, Estado(sesion))) >= 0) {
		if (i == 0) {
			if (sesion.activa) Aviso("SESION", "Ya inicio sesion.");
			else Iniciar_sesion_recepcion(sesion);
		} else if (i == 4) Cerrar_sesion(sesion);
		else if (Con_sesion(sesion)) {
			if (i == 1) Registrar_paciente(sesion);
			else if (i == 2) Registrar_turno();
			else Listado_por_obra_social();
		}
	}
}
void Menu_administracion() {
	const vector<string> opciones = {"Registrar medico", "Registrar usuario de recepcion",
		"Registrar obras sociales y montos", "Liquidacion de medicos", "Empleado con mas registros"};
	void (*const acciones[])() = {Registrar_medico, Registrar_usuario, Registrar_obra_social,
		Liquidacion_de_medicos, Empleado_con_mas_registros};
	int i = 0;
	while ((i = Menu("MODO ADMINISTRACION", opciones, i)) >= 0) acciones[i]();
}

}  // namespace

void Menu_principal() {
	const vector<string> opciones = {"Modo consultorio", "Modo recepcion", "Modo administracion", "Salir"};
	Sesion medico, recepcion;
	int i = 0;
	for (;;) {
		int elegida = Menu("SISTEMA HOSPITALARIO", opciones, i, "Menu principal");
		if (elegida >= 0) i = elegida;
		if (elegida == 0) Menu_consultorio(medico);
		else if (elegida == 1) Menu_recepcion(recepcion);
		else if (elegida == 2) Menu_administracion();
		else {  // Salir o Esc
			Pantalla p("SALIR");
			bool si;
			if (p.Confirmar("Desea cerrar la aplicacion?", si) && si) return;
		}
	}
}
