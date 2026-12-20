// =============================================================================
//  src/interface/Son.cpp
// =============================================================================
#include "interface/Son.h"

#include "NKAudio/NkAudio.h"
#include "NKLogger/NkLog.h"
#include "NKXR/NKXR.h"

namespace interface {

	namespace {
		bool gActif = false;
		audio::AudioSample gSample;
		audio::AudioHandle gVoix;
	} // namespace

	bool DemarrerSon(const math::NkVec3f &position) {
		audio::AudioEngine &moteur = audio::AudioEngine::Instance();
		if (!moteur.Initialize()) {
			logger.Warn("[Son] aucun peripherique audio : la salle reste sans son.");
			return false;
		}
		moteur.GenerateSyntheticHrtf(); // spatialisation 3D sans fichier
		// Le ronronnement : un 110 Hz doux, de 2 s, joué en boucle.
		gSample = audio::AudioGenerator::GenerateTone(110.f, 2.f, audio::WaveformType::SINE, audio::AUDIO_DEFAULT_SAMPLE_RATE, 0.35f);
		if (!gSample.IsValid()) return false;
		audio::VoiceParams p;
		p.looping = true;
		p.volume = 0.8f;
		p.source3d.positional = true;
		p.source3d.position[0] = position.x;
		p.source3d.position[1] = position.y;
		p.source3d.position[2] = position.z;
		p.source3d.minDistance = 0.5f; // à moins de 50 cm, plein volume
		p.source3d.maxDistance = 8.f;  // au-delà de la salle, silence
		gVoix = moteur.Play(gSample, p);
		gActif = gVoix.IsValid();
		logger.Infof("[Son] ronronnement place en %.2f %.2f %.2f : %s\n", position.x, position.y, position.z,
					 gActif ? "joue" : "ECHEC");
		return gActif;
	}

	void PlacerOreille(const math::NkVec3f &position, const math::NkQuatf &orientation) {
		if (!gActif) return;
		const math::NkVec3f avant = xr::NkXrForward(orientation), haut = xr::NkXrUp(orientation);
		audio::AudioEngine &moteur = audio::AudioEngine::Instance();
		moteur.SetListenerPosition(position.x, position.y, position.z);
		moteur.SetListenerOrientation(avant.x, avant.y, avant.z, haut.x, haut.y, haut.z);
	}

	void ArreterSon() {
		if (!gActif) return;
		audio::AudioEngine::Instance().Shutdown();
		gActif = false;
	}

} // namespace interface
