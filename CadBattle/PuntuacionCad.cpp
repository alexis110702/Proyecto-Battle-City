#include "PuntuacionCad.h"

using namespace System;
using namespace System::IO;
using namespace System::Collections::Generic;
using namespace System::Globalization;
using namespace CadBattle;

String^ PuntuacionCad::Ruta() {
	return Path::Combine(AppDomain::CurrentDomain->BaseDirectory, L"puntuaciones.txt");
}

void PuntuacionCad::Guardar(int nivel, int puntuacion) {
	Guardar(L"---", nivel, puntuacion);
}

void PuntuacionCad::Guardar(String^ nombre, int nivel, int puntuacion) {
	try {
		if (String::IsNullOrWhiteSpace(nombre)) nombre = L"---";
		nombre = nombre->Replace(L";", L"")->Trim()->ToUpper();
		String^ linea = String::Format(L"{0:yyyy-MM-dd HH:mm};{1};{2};{3}", DateTime::Now, nivel, puntuacion, nombre);
		File::AppendAllText(Ruta(), linea + Environment::NewLine);
	}
	catch (Exception^) {
	}
}

List<Puntuacion^>^ PuntuacionCad::LeerTodas() {
	List<Puntuacion^>^ lista = gcnew List<Puntuacion^>();
	try {
		String^ ruta = Ruta();
		if (!File::Exists(ruta)) return lista;
		for each (String^ linea in File::ReadAllLines(ruta)) {
			array<String^>^ partes = linea->Split(L';');
			int nivel, puntos;
			if (partes->Length < 3) continue;
			if (!Int32::TryParse(partes[1], nivel) || !Int32::TryParse(partes[2], puntos)) continue;
			DateTime fecha;
			if (!DateTime::TryParseExact(partes[0], L"yyyy-MM-dd HH:mm", CultureInfo::InvariantCulture,
				DateTimeStyles::None, fecha))
				fecha = DateTime::MinValue;
			String^ nombre = L"---";
			if (partes->Length >= 4 && partes[3]->Length > 0) nombre = partes[3];
			lista->Add(gcnew Puntuacion(nombre, nivel, puntos, fecha));
		}
	}
	catch (Exception^) {
	}
	return lista;
}

int PuntuacionCad::Mejor() {
	int mejor = 0;
	for each (Puntuacion^ p in LeerTodas()) {
		if (p->Puntos > mejor) mejor = p->Puntos;
	}
	return mejor;
}

List<Puntuacion^>^ PuntuacionCad::Mejores(int cantidad) {
	List<Puntuacion^>^ todas = LeerTodas();
	// ordenamiento por insercion (de mayor a menor puntaje), suficiente para pocos registros
	for (int i = 1; i < todas->Count; i++) {
		Puntuacion^ actual = todas[i];
		int k = i - 1;
		while (k >= 0 && todas[k]->Puntos < actual->Puntos) {
			todas[k + 1] = todas[k];
			k--;
		}
		todas[k + 1] = actual;
	}
	if (todas->Count > cantidad) todas->RemoveRange(cantidad, todas->Count - cantidad);
	return todas;
}
