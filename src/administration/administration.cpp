#include "administration/administration.h"
#include <cstdio>
#include <cstdlib>
#include "data/storage.h"
#include "ui/ui.h"
#include "utils/validations.h"

using std::string;
using std::vector;

namespace {
string Pesos(double monto) {
	char texto[40];
	snprintf(texto, sizeof(texto), "$ %.2f", monto);
	return texto;
}
void Guardado(Pantalla &p, bool ok, const string &mensaje) {
	p.Escribir(ok ? mensaje : "No se pudo guardar el archivo.", ok ? EXITO : ERROR_);
	p.Pausa();
}
}

void Registrar_medico() {
	Pantalla p("REGISTRAR MEDICO");
	vector<Medico> medicos = Leer<Medico>(ARCHIVO_MEDICOS);
	string nombre, password, especialidad, matricula;
	if (!p.Pedir("Nombre y apellido", nombre, 79, Error_nombre)) return;
	p.Escribir("Password: 6 a 14 caracteres, con mayuscula, minuscula y numero. Sin letras ni numeros consecutivos.", TENUE);
	if (!p.Pedir("Password", password, 14, Error_password, true)) return;
	if (!p.Pedir("Especialidad", especialidad, 39, Error_nombre)) return;
	Medico m = Medico();
	int *dias[6] = {&m.dia_atencion.lunes, &m.dia_atencion.martes, &m.dia_atencion.miercoles,
	                &m.dia_atencion.jueves, &m.dia_atencion.viernes, &m.dia_atencion.sabado};
	bool alguno = false;
	while (!alguno) {
		for (int i = 0; i < 6; i++) {
			bool trabaja;
			if (!p.Confirmar(string("Atiende los ") + DIAS[i] + "?", trabaja)) return;
			*dias[i] = trabaja;
			alguno = alguno || trabaja;
		}
		if (!alguno) p.Escribir("Debe elegir al menos un dia.", ERROR_);
	}
	if (!p.Pedir("Numero de matricula", matricula, 19, [&](const string &s) -> string {
		for (size_t i = 0; i < medicos.size(); i++)
			if (Texto(medicos[i].matricula) == s) return "Esa matricula ya esta registrada.";
		return Error_numero(s);
	})) return;
	Copiar(m.apellido_nombre, nombre);
	Copiar(m.password, password);
	Copiar(m.especialidad, especialidad);
	Copiar(m.matricula, matricula);
	Guardado(p, Agregar(ARCHIVO_MEDICOS, m), "Medico registrado correctamente.");
}

void Registrar_usuario() {
	Pantalla p("REGISTRAR USUARIO DE RECEPCION");
	vector<Usuario> usuarios = Leer<Usuario>(ARCHIVO_USUARIOS);
	string usuario, password, nombre;
	p.Escribir("Usuario: 6 a 9 caracteres, comienza en minuscula, al menos 2 mayusculas y como maximo 3 numeros.", TENUE);
	if (!p.Pedir("Usuario", usuario, 9, [&](const string &s) -> string {
		for (size_t i = 0; i < usuarios.size(); i++)
			if (Texto(usuarios[i].users) == s) return "Ese usuario ya existe.";
		return Error_usuario(s);
	})) return;
	p.Escribir("Password: 6 a 9 caracteres, con mayuscula, minuscula y numero. Sin letras ni numeros consecutivos.", TENUE);
	if (!p.Pedir("Password", password, 9, Error_password, true)) return;
	if (!p.Pedir("Nombre y apellido", nombre, 69, Error_nombre)) return;
	Usuario u = Usuario();
	Copiar(u.users, usuario);
	Copiar(u.password, password);
	Copiar(u.apellido_nombre, nombre);
	Guardado(p, Agregar(ARCHIVO_USUARIOS, u), "Usuario registrado correctamente.");
}

void Registrar_obra_social() {
	Pantalla p("REGISTRAR OBRA SOCIAL");
	vector<Obra_social> obras = Leer<Obra_social>(ARCHIVO_OBRAS);
	string nombre, monto;
	if (!p.Pedir("Nombre de la obra social", nombre, 19, [&](const string &s) -> string {
		for (size_t i = 0; i < obras.size(); i++)
			if (Iguales(Texto(obras[i].nombre), s)) return "Esa obra social ya esta registrada.";
		return s.size() < 2 ? "Debe tener al menos 2 caracteres." : "";
	})) return;
	if (!p.Pedir("Importe por consulta", monto, 12, [](const string &s) -> string {
		char *fin;
		double v = strtod(s.c_str(), &fin);
		return !s.empty() && *fin == '\0' && v >= 0 && v < 1e9 ? "" : "Ingrese un importe, por ejemplo 1500.50";
	})) return;
	Obra_social o = Obra_social();
	Copiar(o.nombre, Minusculas(nombre));
	o.monto = (float)atof(monto.c_str());
	Guardado(p, Agregar(ARCHIVO_OBRAS, o), "Obra social registrada correctamente.");
}

// Suma, por cada medico, el importe de la obra social del paciente de cada turno
void Liquidacion_de_medicos() {
	Pantalla p("LIQUIDACION DE MEDICOS");
	vector<Medico> medicos = Leer<Medico>(ARCHIVO_MEDICOS);
	vector<Turno> turnos = Leer<Turno>(ARCHIVO_TURNOS);
	vector<Paciente> pacientes = Leer<Paciente>(ARCHIVO_PACIENTES);
	vector<Obra_social> obras = Leer<Obra_social>(ARCHIVO_OBRAS);
	if (medicos.empty()) p.Escribir("No hay medicos registrados.", ERROR_);
	p.Escribir("Incluye todos los turnos registrados. Los pacientes sin obra social suman $ 0.", TENUE);
	for (size_t i = 0; i < medicos.size(); i++) {
		int cantidad = 0;
		double total = 0;
		for (size_t t = 0; t < turnos.size(); t++) {
			if (Texto(turnos[t].matricula) != Texto(medicos[i].matricula)) continue;
			cantidad++;
			for (size_t k = 0; k < pacientes.size(); k++) {
				if (Texto(pacientes[k].dni) != Texto(turnos[t].dni_del_paciente)) continue;
				for (size_t o = 0; o < obras.size(); o++)
					if (Iguales(Texto(obras[o].nombre), Texto(pacientes[k].nombre_obra_social))) {
						total += obras[o].monto;
						break;
					}
				break;
			}
		}
		p.Escribir(Texto(medicos[i].apellido_nombre) + " (mat. " + Texto(medicos[i].matricula) + "): " +
		           std::to_string(cantidad) + " turnos, " + Pesos(total), DESTACADO);
	}
	p.Pausa();
}

void Empleado_con_mas_registros() {
	vector<Usuario> usuarios = Leer<Usuario>(ARCHIVO_USUARIOS);
	int mayor = 0;
	string nombre;
	for (size_t i = 0; i < usuarios.size(); i++)
		if (usuarios[i].cantidad_de_registros > mayor) {
			mayor = usuarios[i].cantidad_de_registros;
			nombre = Texto(usuarios[i].apellido_nombre);
		}
	Aviso("EMPLEADO CON MAS REGISTROS",
	      mayor ? nombre + " - pacientes registrados: " + std::to_string(mayor) : "Todavia no hay registros de pacientes.",
	      mayor ? DESTACADO : NORMAL);
}
