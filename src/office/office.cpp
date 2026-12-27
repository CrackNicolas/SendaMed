#include "office/office.h"
#include <cstdio>
#include "data/storage.h"
#include "ui/ui.h"
#include "utils/validations.h"

using std::string;
using std::vector;

namespace {

string Numero(float v) {
	char texto[32];
	snprintf(texto, sizeof(texto), "%.2f", v);
	return texto;
}
void Ficha(const Paciente &x) {
	Pantalla p("DATOS DEL PACIENTE NRO " + std::to_string(x.nro_paciente));
	p.Escribir("Nombre y apellido: " + Texto(x.apellido_nombre), DESTACADO);
	p.Escribir("DNI: " + Texto(x.dni));
	p.Escribir("Fecha de nacimiento: " + Formato(x.fecha_nacimiento));
	p.Escribir("Domicilio: " + Texto(x.domicilio));
	p.Escribir("Localidad: " + Texto(x.localidad));
	p.Escribir("Altura: " + Numero(x.altura) + " m");
	p.Escribir("Peso: " + Numero(x.peso) + " kg");
	p.Escribir("Obra social: " + (x.obra_social ? Texto(x.nombre_obra_social) : string("no tiene")));
	if (x.obra_social) p.Escribir("Numero de afiliado: " + Texto(x.numero_de_afiliado));
	p.Pausa();
}

}  // namespace

void Ver_turnos(const Sesion &sesion) {
	Fecha fecha = Hoy();
	{
		Pantalla p("LISTA DE ESPERA");
		string texto;
		if (!p.Pedir("Fecha (DD/MM/AAAA). Enter para hoy, " + Formato(fecha), texto, 10, [&](const string &s) -> string {
			return s.empty() || Leer_fecha(s, fecha) ? "" : "Fecha no valida.";
		})) return;
	}
	vector<Turno> turnos = Leer<Turno>(ARCHIVO_TURNOS);
	vector<Paciente> pacientes = Leer<Paciente>(ARCHIVO_PACIENTES);
	vector<Paciente> espera;
	vector<string> opciones;
	for (size_t t = 0; t < turnos.size(); t++) {
		if (Texto(turnos[t].matricula) != sesion.clave || Orden(turnos[t].fecha_turno) != Orden(fecha)) continue;
		for (size_t i = 0; i < pacientes.size(); i++)
			if (Texto(pacientes[i].dni) == Texto(turnos[t].dni_del_paciente)) {
				espera.push_back(pacientes[i]);
				opciones.push_back(std::to_string(espera.size()) + ". " + Texto(pacientes[i].apellido_nombre));
				break;
			}
	}
	if (espera.empty()) {
		Aviso("LISTA DE ESPERA", "No hay pacientes para el " + Formato(fecha) + ".");
		return;
	}
	int elegida = 0;
	while ((elegida = Menu("PACIENTES DEL " + Formato(fecha), opciones, elegida, "Elija uno para ver sus datos")) >= 0)
		Ficha(espera[elegida]);
}

void Evolucion_de_paciente() {
	vector<string> opciones;
	opciones.push_back("Registrar evolucion");
	opciones.push_back("Ver evolucion");
	int opcion = Menu("EVOLUCION DE PACIENTES", opciones);
	if (opcion < 0) return;

	Pantalla p(opcion == 0 ? "REGISTRAR EVOLUCION" : "VER EVOLUCION");
	vector<Paciente> pacientes = Leer<Paciente>(ARCHIVO_PACIENTES);
	size_t k = 0;
	string dni;
	if (pacientes.empty()) {
		p.Escribir("Todavia no hay pacientes registrados.", ERROR_);
		p.Pausa();
		return;
	}
	if (!p.Pedir("DNI del paciente", dni, 10, [&](const string &s) -> string {
		for (k = 0; k < pacientes.size(); k++)
			if (Texto(pacientes[k].dni) == s) return "";
		return "No hay un paciente con ese DNI.";
	})) return;
	p.Escribir("Paciente: " + Texto(pacientes[k].apellido_nombre), TENUE);

	if (opcion == 0) {
		string detalle;
		if (!p.Pedir("Evolucion (hasta 299 caracteres)", detalle, 299, Error_texto)) return;
		Evolucion e = Evolucion();
		e.paciente = pacientes[k];
		Copiar(e.registro_evolucion_paciente, detalle);
		bool ok = Agregar(ARCHIVO_EVOLUCIONES, e);
		p.Escribir(ok ? "Evolucion guardada." : "No se pudo guardar el archivo.", ok ? EXITO : ERROR_);
	} else {
		vector<Evolucion> historia = Leer<Evolucion>(ARCHIVO_EVOLUCIONES);
		int cantidad = 0;
		for (size_t i = 0; i < historia.size(); i++)
			if (Texto(historia[i].paciente.dni) == dni)
				p.Escribir(std::to_string(++cantidad) + ". " + Texto(historia[i].registro_evolucion_paciente));
		if (!cantidad) p.Escribir("No hay registros de evolucion.");
	}
	p.Pausa();
}
