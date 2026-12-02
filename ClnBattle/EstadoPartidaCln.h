#pragma once

using namespace CadBattle;

namespace ClnBattle {
	ref class FachadaJuego;   // declaracion adelantada (contexto del patron State)

	// =====================================================================
	//  PATRON STATE (comportamiento)
	//  La partida cambia de comportamiento segun la fase en la que esta
	//  (menu, preparando, jugando, pausa, nivel completado, fin).
	//  Cada fase es una clase: la fachada (contexto) solo delega en el estado
	//  actual, y es el propio estado quien decide a que otro estado pasar.
	//  Cada estado tambien define su propio menu de opciones (si lo tiene).
	// =====================================================================

	/// Estado abstracto
	public ref class EstadoPartida abstract {
	public:
		property int Ticks;        // tiempo que lleva en este estado (en ticks de 30 ms)
		property int Seleccion;    // opcion resaltada del menu del estado

		virtual property FasePartida Fase { FasePartida get() abstract; }

		/// Cantidad de opciones del menu de este estado (0 = sin menu)
		virtual property int CantidadOpciones { int get() { return 0; } }
		/// Texto de la opcion i (puede depender de la configuracion, ej. "DIFICULTAD: NORMAL")
		virtual System::String^ TextoOpcion(FachadaJuego^ juego, int indice) { return System::String::Empty; }

		virtual void Entrar(FachadaJuego^ juego) {}
		virtual void Actualizar(FachadaJuego^ juego, int direccion, bool dispara) {}
		virtual void Confirmar(FachadaJuego^ juego) {}     // tecla Enter
		virtual void Pausar(FachadaJuego^ juego) {}        // tecla P
		virtual void Cancelar(FachadaJuego^ juego) {}      // tecla Esc
		virtual void Reiniciar(FachadaJuego^ juego) {}     // tecla R

		/// Flechas en los menus: arriba/abajo cambian la opcion resaltada
		virtual void Navegar(FachadaJuego^ juego, int dx, int dy) {
			int n = CantidadOpciones;
			if (n > 0 && dy != 0) Seleccion = (Seleccion + dy + n) % n;
		}
	};

	/// Pantalla de titulo: JUGAR / DIFICULTAD / SONIDO + ranking
	public ref class EstadoMenu : public EstadoPartida {
	public:
		virtual property FasePartida Fase { FasePartida get() override { return FasePartida::Menu; } }
		virtual property int CantidadOpciones { int get() override { return 3; } }
		virtual System::String^ TextoOpcion(FachadaJuego^ juego, int indice) override;
		virtual void Confirmar(FachadaJuego^ juego) override;
		virtual void Cancelar(FachadaJuego^ juego) override;
		virtual void Navegar(FachadaJuego^ juego, int dx, int dy) override;
	};

	/// Cuenta regresiva "NIVEL N - ¡Preparate!" antes de empezar a jugar
	public ref class EstadoPreparando : public EstadoPartida {
	public:
		virtual property FasePartida Fase { FasePartida get() override { return FasePartida::Preparando; } }
		virtual void Actualizar(FachadaJuego^ juego, int direccion, bool dispara) override;
		virtual void Confirmar(FachadaJuego^ juego) override;
		virtual void Cancelar(FachadaJuego^ juego) override;
	};

	/// Partida en curso: aqui corre la logica del juego
	public ref class EstadoJugando : public EstadoPartida {
	public:
		virtual property FasePartida Fase { FasePartida get() override { return FasePartida::Jugando; } }
		virtual void Actualizar(FachadaJuego^ juego, int direccion, bool dispara) override;
		virtual void Pausar(FachadaJuego^ juego) override;
		virtual void Cancelar(FachadaJuego^ juego) override;
	};

	/// Juego detenido: CONTINUAR / REINICIAR / MENU PRINCIPAL
	public ref class EstadoPausa : public EstadoPartida {
	public:
		virtual property FasePartida Fase { FasePartida get() override { return FasePartida::Pausa; } }
		virtual property int CantidadOpciones { int get() override { return 3; } }
		virtual System::String^ TextoOpcion(FachadaJuego^ juego, int indice) override;
		virtual void Confirmar(FachadaJuego^ juego) override;
		virtual void Pausar(FachadaJuego^ juego) override;
		virtual void Cancelar(FachadaJuego^ juego) override;
		virtual void Reiniciar(FachadaJuego^ juego) override;
	};

	/// Resumen del nivel superado; continua solo o con Enter
	public ref class EstadoNivelCompletado : public EstadoPartida {
	public:
		virtual property FasePartida Fase { FasePartida get() override { return FasePartida::NivelCompletado; } }
		virtual void Actualizar(FachadaJuego^ juego, int direccion, bool dispara) override;
		virtual void Confirmar(FachadaJuego^ juego) override;
	private:
		void Continuar(FachadaJuego^ juego);
	};

	/// Fin de la partida (victoria o derrota): iniciales para el ranking y
	/// luego JUGAR DE NUEVO / MENU PRINCIPAL
	public ref class EstadoFinPartida : public EstadoPartida {
	public:
		EstadoFinPartida(bool victoria) { esVictoria = victoria; }
		virtual property FasePartida Fase {
			FasePartida get() override { return esVictoria ? FasePartida::Victoria : FasePartida::Derrota; }
		}
		virtual property int CantidadOpciones { int get() override { return 2; } }
		virtual System::String^ TextoOpcion(FachadaJuego^ juego, int indice) override;
		virtual void Entrar(FachadaJuego^ juego) override;
		virtual void Confirmar(FachadaJuego^ juego) override;
		virtual void Cancelar(FachadaJuego^ juego) override;
	private:
		bool esVictoria;
	};
}
