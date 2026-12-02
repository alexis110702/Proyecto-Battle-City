#pragma once

namespace CadBattle {
	using namespace System;

	/// Acceso a datos: lee los archivos de texto de los niveles (carpeta "niveles")
	public ref class NivelCad abstract sealed {
	public:
		static array<String^>^ Leer(int nivel);
	};
}
