#pragma once

using namespace System;
using namespace System::IO;
using namespace System::Text;
using namespace System::Runtime::InteropServices;

namespace warstrategy {

	public ref class AudioManager
	{
	private:
		[DllImport("winmm.dll", CharSet = CharSet::Auto)]
			static int mciSendString(String^ comando, StringBuilder^ retorno, int tamanoRetorno, IntPtr hwndCallback);

		static String^ rutaMusicaActual = L"";
		static bool silenciado = false;

		static String^ ResolverRutaAudio(String^ rutaRelativa)
		{
			if (File::Exists(rutaRelativa))
			{
				return Path::GetFullPath(rutaRelativa);
			}

			String^ rutaBase = System::Windows::Forms::Application::StartupPath;
			String^ rutaCombinada = Path::Combine(rutaBase, rutaRelativa);
			if (File::Exists(rutaCombinada))
			{
				return Path::GetFullPath(rutaCombinada);
			}

			return L"";
		}

	public:
		static void ReproducirMusica(String^ rutaRelativa)
		{
			if (silenciado)
			{
				return;
			}

			String^ rutaCompleta = ResolverRutaAudio(rutaRelativa);
			if (String::IsNullOrEmpty(rutaCompleta))
			{
				return;
			}

			if (rutaMusicaActual == rutaCompleta)
			{
				return;
			}

			DetenerMusica();
			rutaMusicaActual = rutaCompleta;

			String^ cmdAbrir = L"open \"" + rutaCompleta + L"\" alias musicaFondo";
			mciSendString(cmdAbrir, nullptr, 0, IntPtr::Zero);
			mciSendString(L"play musicaFondo repeat", nullptr, 0, IntPtr::Zero);
		}

		static void DetenerMusica()
		{
			mciSendString(L"stop musicaFondo", nullptr, 0, IntPtr::Zero);
			mciSendString(L"close musicaFondo", nullptr, 0, IntPtr::Zero);
			rutaMusicaActual = L"";
		}

		static void EstablecerSilencio(bool estado)
		{
			silenciado = estado;
			if (silenciado)
			{
				DetenerMusica();
			}
		}

		static bool EstaSilenciado()
		{
			return silenciado;
		}
	};
}