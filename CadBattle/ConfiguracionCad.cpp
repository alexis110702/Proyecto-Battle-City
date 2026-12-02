#include "ConfiguracionCad.h"

using namespace System;
using namespace System::IO;
using namespace CadBattle;

String^ ConfiguracionCad::Ruta() {
	return Path::Combine(AppDomain::CurrentDomain->BaseDirectory, L"configuracion.txt");
}

Preferencias^ ConfiguracionCad::Leer() {
	Preferencias^ p = gcnew Preferencias();
	try {
		String^ ruta = Ruta();
		if (!File::Exists(ruta)) return p;
		array<String^>^ partes = File::ReadAllText(ruta)->Trim()->Split(L';');
		int dificultad, sonido;
		if (partes->Length >= 1 && Int32::TryParse(partes[0], dificultad) && dificultad >= 0 && dificultad <= 2)
			p->Dificultad = static_cast<NivelDificultad>(dificultad);
		if (partes->Length >= 2 && Int32::TryParse(partes[1], sonido))
			p->SonidoActivo = (sonido != 0);
	}
	catch (Exception^) {
	}
	return p;
}

void ConfiguracionCad::Guardar(Preferencias^ p) {
	try {
		String^ texto = String::Format(L"{0};{1}", static_cast<int>(p->Dificultad), p->SonidoActivo ? 1 : 0);
		File::WriteAllText(Ruta(), texto);
	}
	catch (Exception^) {
	}
}
