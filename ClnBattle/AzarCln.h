#pragma once

namespace ClnBattle {
	/// PATRON SINGLETON (creacional)
	/// Generador de numeros aleatorios unico y compartido por toda la logica del juego.
	/// Si cada clase creara su propio Random al mismo tiempo, todos tendrian la misma semilla
	/// y producirian la misma secuencia; con una sola instancia global se evita ese problema.
	public ref class AzarCln sealed {
	public:
		/// Punto de acceso global a la unica instancia (se crea la primera vez que se pide)
		static property AzarCln^ Instancia {
			AzarCln^ get() {
				if (instancia == nullptr) instancia = gcnew AzarCln();
				return instancia;
			}
		}

		/// Devuelve un entero en [minimo, maximo)
		int Entre(int minimo, int maximo);
		/// Devuelve true con la probabilidad indicada (0..100)
		bool Probabilidad(int porcentaje);

	private:
		AzarCln();                        // constructor privado: nadie mas puede crear instancias
		static AzarCln^ instancia;          // los miembros estaticos administrados inician en nullptr
		System::Random^ aleatorio;
	};
}
