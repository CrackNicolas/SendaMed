// Lectura y escritura de los archivos .dat
#ifndef STORAGE_H
#define STORAGE_H

#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
#include "data/models.h"

extern const char *const ARCHIVO_PACIENTES, *const ARCHIVO_MEDICOS, *const ARCHIVO_TURNOS,
	*const ARCHIVO_USUARIOS, *const ARCHIVO_OBRAS, *const ARCHIVO_EVOLUCIONES;

// Devuelve todos los registros. Si el archivo no existe, devuelve una lista vacia.
template <class T> std::vector<T> Leer(const char *archivo) {
	std::vector<T> lista;
	if (FILE *f = fopen(archivo, "rb")) {
		T registro;
		while (fread(&registro, sizeof(T), 1, f) == 1) lista.push_back(registro);
		fclose(f);
	}
	return lista;
}
template <class T> bool Agregar(const char *archivo, const T &registro) {
	FILE *f = fopen(archivo, "ab");
	if (!f) return false;
	bool ok = fwrite(&registro, sizeof(T), 1, f) == 1;
	return fclose(f) == 0 && ok;
}
// Reemplaza el registro que esta en la posicion indicada
template <class T> bool Actualizar(const char *archivo, size_t posicion, const T &registro) {
	FILE *f = fopen(archivo, "r+b");
	if (!f) return false;
	bool ok = fseek(f, (long)(posicion * sizeof(T)), SEEK_SET) == 0 && fwrite(&registro, sizeof(T), 1, f) == 1;
	return fclose(f) == 0 && ok;
}
// Copia un texto a un campo fijo sin pasarse nunca del tamano
template <size_t N> void Copiar(char (&destino)[N], const std::string &origen) {
	strncpy(destino, origen.c_str(), N - 1);
	destino[N - 1] = '\0';
}
// Lee un campo fijo aunque un registro viejo no tenga el fin de texto
template <size_t N> std::string Texto(const char (&campo)[N]) {
	size_t largo = 0;
	while (largo < N && campo[largo]) largo++;
	return std::string(campo, largo);
}

#endif
