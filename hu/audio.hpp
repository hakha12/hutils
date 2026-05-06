#pragma once

#include <memory>

#include <raylib.h>

namespace hu {

	template <typename T>
	class Audio {
		public:
			Audio() = default;
			virtual ~Audio() = default;

			virtual void set_audio(std::shared_ptr<T> data) = 0;
			virtual void set_volume(float volume) = 0;

			virtual void play() = 0;
			virtual void pause() = 0;
			virtual void resume() = 0;
			virtual void stop() = 0;

			virtual const bool& is_playing() = 0;

			virtual void update() = 0;
	};

	class MusicStream : public Audio<Music> {
		public:
			MusicStream() = default;

			void set_audio(std::shared_ptr<Music> data) override {
				_music = data;
			}

			void play() override {
				PlayMusicStream(*_music);
			}

			void pause() override {
				PauseMusicStream(*_music);
			}

			void resume() override {
				ResumeMusicStream(*_music);
			}

			void stop() override {
				StopMusicStream(*_music);
			}

			const bool& is_playing() override {
				IsMusicStreamPlaying(*_music);
			}

			void update() override {
				UpdateMusicStream(*_music);
			}
		
		private:
			std::shared_ptr<Music> _music;
	};

	class SoundEffect {
		public:
			SoundEffect() = default;

			void set_sound(std::shared_ptr<Sound> sound){
				_sound = sound;
			}

			void play(){
				PlaySound(*_sound);
			}

			void pause(){
				PauseSound(*_sound);
			}

			void resume(){
				ResumeSound(*_sound);
			}

			void stop(){
				StopSound(*_sound);
			}

			const bool is_playing(){
				return IsSoundPlaying(*_sound);
			}
		
		private:
			std::shared_ptr<Sound> _sound;
	};
}