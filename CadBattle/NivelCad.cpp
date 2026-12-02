#include "NivelCad.h"

using namespace System;
using namespace System::IO;
using namespace CadBattle;

array<String^>^ NivelCad::Leer(int nivel) {
	String^ carpeta = Path::Combine(AppDomain::CurrentDomain->BaseDirectory, L"niveles");
	String^ ruta = Path::Combine(carpeta, String::Format(L"nivel-{0}.txt", nivel));
	if (!File::Exists(ruta))
		throw gcnew FileNotFoundException(String::Format(L"No se encontró el archivo del nivel {0}.", nivel), ruta);
	return File::ReadAllLines(ruta);
}
