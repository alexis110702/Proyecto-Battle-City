#pragma once

using namespace CadBattle;

namespace ClnBattle {
	using namespace System::Collections::Generic;

	// =====================================================================
	//  PATRON OBSERVER (comportamiento)
	//  La logica del juego (sujeto) avisa lo que sucede sin saber quien escucha.
	//  La capa de presentacion se suscribe para mostrar efectos (puntos flotantes,
	//  temblor de pantalla, particulas) y EstadisticasCln para contar lo ocurrido.
	//  Asi ClnBattle no depende de CpBattle: se respeta la arquitectura de 3 capas.
	// =====================================================================

	public enum class TipoEvento {
		EnemigoAparecio,
		EnemigoGolpeado,      // impacto que no lo destruye (tanque pesado)
		EnemigoDestruido,
		JugadorGolpeado,      // pierde una vida
		JugadorReaparecio,
		PowerUpAparecio,
		PowerUpRecogido,
		LadrilloDestruido,
		BaseDestruida,
		Disparo,              // el jugador disparo
		Combo,                // Valor = tamano del combo (2, 3, ...)
		AceroGolpeado         // un disparo del jugador reboto en acero
	};

	/// Datos de un suceso del juego (posicion central en pixeles y un valor asociado)
	public ref class EventoJuego {
	public:
		property TipoEvento Tipo;
		property int X;
		property int Y;
		property int Valor;      // puntos ganados, tipo de power-up, etc.

		EventoJuego(TipoEvento tipo, int x, int y, int valor) {
			Tipo = tipo;
			X = x;
			Y = y;
			Valor = valor;
		}
	};

	/// Observador: cualquiera que quiera enterarse de los eventos del juego
	public interface class IObservadorJuego {
		void AlOcurrir(EventoJuego^ evento);
	};

	/// Sujeto: mantiene la lista de observadores y les notifica cada evento
	public ref class NotificadorJuego {
	public:
		NotificadorJuego() {
			observadores = gcnew List<IObservadorJuego^>();
		}

		void Suscribir(IObservadorJuego^ o) {
			if (o != nullptr && !observadores->Contains(o)) observadores->Add(o);
		}

		void Desuscribir(IObservadorJuego^ o) {
			observadores->Remove(o);
		}

		void Notificar(TipoEvento tipo, int x, int y, int valor) {
			EventoJuego^ evento = gcnew EventoJuego(tipo, x, y, valor);
			for (int i = 0; i < observadores->Count; i++)
				observadores[i]->AlOcurrir(evento);
		}

		/// Atajo: notifica usando el centro de una entidad
		void Notificar(TipoEvento tipo, Entidad^ origen, int valor) {
			Notificar(tipo, origen->X + origen->Ancho / 2, origen->Y + origen->Alto / 2, valor);
		}

	private:
		List<IObservadorJuego^>^ observadores;
	};

	/// Observador concreto de la capa de negocio: lleva las estadisticas del nivel
	public ref class EstadisticasCln : public IObservadorJuego {
	public:
		property int Destruidos;
		property int PowerUps;
		property int LadrillosRotos;
		property int VidasPerdidas;

		EstadisticasCln() { Reiniciar(); }

		void Reiniciar() {
			Destruidos = 0;
			PowerUps = 0;
			LadrillosRotos = 0;
			VidasPerdidas = 0;
		}

		virtual void AlOcurrir(EventoJuego^ e) {
			switch (e->Tipo) {
			case TipoEvento::EnemigoDestruido: Destruidos++; break;
			case TipoEvento::PowerUpRecogido: PowerUps++; break;
			case TipoEvento::LadrilloDestruido: LadrillosRotos++; break;
			case TipoEvento::JugadorGolpeado: VidasPerdidas++; break;
			default: break;
			}
		}
	};
}
