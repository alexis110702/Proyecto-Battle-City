#pragma once

namespace CadBattle {
	// El orden coincide con las columnas del atlas de sprites de tanques
	public enum class Direccion { Arriba = 0, Izquierda = 1, Abajo = 2, Derecha = 3 };
	public enum class TipoBloque { Ladrillo, Acero, Agua, Arbusto, Base, Bonus };
	public enum class TipoEnemigo { Basico, Rapido, Pesado };
	public enum class TipoPowerUp { Velocidad, Resistencia, Disparo };
	public enum class EstadoTanque { Vivo, Explotando, Destruido };
	public enum class ResultadoJuego { EnCurso, Victoria, Derrota };
	// Fase (pantalla) en la que se encuentra la partida: la usa el patron State de ClnBattle
	public enum class FasePartida { Menu, Preparando, Jugando, Pausa, NivelCompletado, Victoria, Derrota };
	// Dificultad elegida en el menu (afecta vidas, cantidad de enemigos y enemigos simultaneos)
	public enum class NivelDificultad { Facil = 0, Normal = 1, Dificil = 2 };
}
