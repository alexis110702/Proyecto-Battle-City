#pragma once

namespace CpBattle {
	using namespace System;
	using namespace System::IO;
	using namespace System::Media;
	using namespace System::Collections::Generic;
	using namespace CadBattle;
	using namespace ClnBattle;

	/// SEGUNDO OBSERVADOR CONCRETO de la presentacion (patron Observer).
	/// Traduce los eventos del juego en efectos de sonido 8-bit (carpeta "sonidos").
	/// Se agrego sin tocar una sola linea de la capa de negocio: esa es la ventaja del patron.
	/// SoundPlayer reproduce un sonido a la vez, por eso cada sonido tiene una prioridad:
	/// un disparo no interrumpe una explosion, pero una explosion si interrumpe un disparo.
	public ref class SonidoCp : public IObservadorJuego {
	public:
		property bool Activo;

		SonidoCp(String^ carpeta) {
			Activo = true;
			sonidos = gcnew Dictionary<String^, SoundPlayer^>();
			array<String^>^ nombres = gcnew array<String^>{
				L"disparo", L"explosion", L"acero", L"ladrillo", L"golpe", L"powerup", L"combo", L"base",
				L"navegar", L"seleccionar", L"pausa", L"inicio", L"nivel", L"victoria", L"derrota" };
			for each (String^ n in nombres) {
				try {
					String^ ruta = Path::Combine(carpeta, n + L".wav");
					if (!File::Exists(ruta)) continue;
					SoundPlayer^ sp = gcnew SoundPlayer(ruta);
					sp->Load();
					sonidos->Add(n, sp);
				}
				catch (Exception^) {
					// si un sonido falta o esta danado el juego sigue funcionando en silencio
				}
			}
		}

		virtual void AlOcurrir(EventoJuego^ e) {
			switch (e->Tipo) {
			case TipoEvento::Disparo: Reproducir(L"disparo", 1, 4); break;
			case TipoEvento::LadrilloDestruido: Reproducir(L"ladrillo", 1, 3); break;
			case TipoEvento::AceroGolpeado: Reproducir(L"acero", 2, 4); break;
			case TipoEvento::EnemigoGolpeado: Reproducir(L"acero", 2, 4); break;
			case TipoEvento::EnemigoDestruido: Reproducir(L"explosion", 3, 10); break;
			case TipoEvento::Combo: Reproducir(L"combo", 4, 6); break;
			case TipoEvento::PowerUpRecogido: Reproducir(L"powerup", 4, 10); break;
			case TipoEvento::JugadorGolpeado: Reproducir(L"golpe", 5, 16); break;
			case TipoEvento::BaseDestruida: Reproducir(L"base", 6, 36); break;
			default: break;
			}
		}

		/// prioridad: 1 (baja) .. 9 (alta); duracion: ticks durante los que no se deja interrumpir
		void Reproducir(String^ nombre, int prioridad, int duracion) {
			if (!Activo) return;
			if (ticksOcupado > 0 && prioridad < prioridadActual) return;
			SoundPlayer^ sp;
			if (!sonidos->TryGetValue(nombre, sp)) return;
			try {
				sp->Play();
				prioridadActual = prioridad;
				ticksOcupado = duracion;
			}
			catch (Exception^) {
			}
		}

		/// Sonidos de interfaz y jingles: siempre suenan
		void Interfaz(String^ nombre, int duracion) {
			ticksOcupado = 0;
			Reproducir(nombre, 9, duracion);
		}

		void Actualizar() {
			if (ticksOcupado > 0) ticksOcupado--;
		}

		void Detener() {
			SoundPlayer^ sp;
			if (sonidos->TryGetValue(L"navegar", sp)) {
				try { sp->Stop(); }
				catch (Exception^) {}
			}
			ticksOcupado = 0;
		}

	private:
		Dictionary<String^, SoundPlayer^>^ sonidos;
		int prioridadActual;
		int ticksOcupado;
	};
}
