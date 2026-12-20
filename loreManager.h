#pragma once
#include "LoreEvent.h"
#include "LoreViewer.h"

using namespace std;

namespace warstrategy
{
	class LoreManager {
	private:
		vector<LoreEvent> eventos;

		string ResolverRutaImagen(System::String^ rutaSinExtension)
		{
			cli::array<System::String^>^ extensiones = gcnew cli::array<System::String^>{ L".png", L".jpg", L".jpeg" };
			String^ carpetaJuego = Application::StartupPath;

			for (int i = 0; i < extensiones->Length; i++)
			{
				String^ candidataRelativa = rutaSinExtension + extensiones[i];
				if (System::IO::File::Exists(candidataRelativa))
				{
					return msclr::interop::marshal_as<string>(candidataRelativa);
				}

				String^ candidataCompleta = System::IO::Path::Combine(carpetaJuego, candidataRelativa);
				if (System::IO::File::Exists(candidataCompleta))
				{
					return msclr::interop::marshal_as<string>(candidataCompleta);
				}
			}

			String^ fallback = System::IO::Path::Combine(carpetaJuego, rutaSinExtension + L".png");
			return msclr::interop::marshal_as<string>(fallback);
		}

	public:
		void MostrarDialogo(string nombre, string texto, System::String^ rutaBase, LoreViewer^ visor)
		{
			if (visor == nullptr)
				return;

			string imagePath = ResolverRutaImagen(rutaBase);
			LoreEvent evento(nombre, imagePath, texto);
			visor->MostrarEvento(&evento);
		}

		void EncolarDialogo(string nombre, string texto, System::String^ rutaBase, LoreViewer^ visor)
		{
			if (visor == nullptr)
				return;

			string imagePath = ResolverRutaImagen(rutaBase);
			LoreEvent evento(nombre, imagePath, texto);
			visor->EncolarEvento(&evento);
		}

		void AgregarEvento(string titulo, string imagen, string texto) {
			eventos.emplace_back(titulo, imagen, texto);
		}

		LoreEvent* BuscarEvento(int indice) {
			if (indice < 0 || indice >= (int)eventos.size())
			{
				return nullptr;
			}
			return &eventos[indice];
		}

		int cantidadEventos()
		{
			return (int)eventos.size();
		}

		LoreEvent* CrearEvento(string titulo, string imagen, string texto) {
			return new LoreEvent(titulo, imagen, texto);
		}

		// ---------------------------------------------------------------------------------------------

		void DispararInicioEscenario(int idEscenario, LoreViewer^ visor)
		{
			if (visor == nullptr)
				return;

			if (idEscenario == 1)
			{
				// nivel 1
				MostrarDialogo(
					"Coronel General Konstantin Rokossovski",
					"Frente del Don - Operacion Urano: Llega la Orden N. 227 de Stalin: 'Ni un paso atras!'. Rokossovski asiente con firmeza y ordena iniciar el avance de la pinza norte sovietica para cercar al 6. Ejercito aleman de Friedrich Paulus.",
					L"Assets/Lore/rokossovski",
					visor
				);
			}
			else if (idEscenario == 2)
			{
				// nivel 2
				MostrarDialogo(
					"Comandante Supremo Dwight D. Eisenhower",
					"Tras retrasar el desembarco del 5 al 6 de junio esperando una ventana meteorologica favorable, Eisenhower desea buena suerte al General Bernard Montgomery y dirige estas palabras a sus tropas: 'Los ojos del mundo estan posados sobre ustedes. La esperanza y las plegarias de millones de americanos marchan con ustedes.'",
					L"Assets/Lore/eisenhower",
					visor
				);

				EncolarDialogo(
					"General Bernard Montgomery (21. Grupo de Ejercitos)",
					"Al mando de todas las fuerzas terrestres aliadas del desembarco, Montgomery ordena iniciar el asalto sobre las playas de Normandia para asegurar la cabeza de playa y romper las defensas del Muro Atlantico.",
					L"Assets/Lore/montgomery",
					visor
				);
			}
		}

		void DispararMitadBatalla(int idEscenario, LoreViewer^ visor)
		{
			if (visor == nullptr)
				return;

			if (idEscenario == 1)
			{
				// Mitad de tropas alemanas destruidas en Stalingrado
				MostrarDialogo(
					"Directiva Personal de Hitler - Alto Mando Aleman",
					"Con la mitad de sus tropas destruidas y el cerco cerrandose sobre Stalingrado, el comandante aleman recibe una directiva personal de Hitler: 'Halten bis zum letzten Mann' — Resistir hasta el ultimo hombre.",
					L"Assets/Lore/hitler",
					visor
				);
			}
		}

		void DispararFinalEscenario(int idEscenario, LoreViewer^ visor)
		{
			if (visor == nullptr)
				return;

			if (idEscenario == 1)
			{
				// Victoria en Stalingrado: rendicion de Paulus
				MostrarDialogo(
					"Mariscal de Campo Friedrich Paulus",
					"Rodeado y sin suministros, Friedrich Wilhelm Paulus —ascendido a Mariscal de Campo hace apenas unos dias— se rinde frente a las tropas sovieticas. Un hecho insolito: hasta aquel entonces, ningun mariscal aleman se habia rendido jamas.",
					L"Assets/Lore/paulus",
					visor
				);
			}
			else if (idEscenario == 2)
			{
				// Victoria en Normandia: reaccion de Rommel
				MostrarDialogo(
					"Mariscal de Campo Erwin Rommel",
					"Mientras las tropas aliadas festejan la victoria en las playas de Normandia, en Alemania Erwin Rommel —responsable de evitar los desembarcos aliados por el Atlantico— se entera de la invasion mientras celebraba el cumpleanos de su esposa.",
					L"Assets/Lore/rommel",
					visor
				);
			}
		}
	};
}