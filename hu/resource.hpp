#pragma once

#include <string>
#include <memory>
#include <unordered_map>

#include <raylib.h>

namespace hu {
	template <typename T>
	class ResourceManager {
		public:
			std::shared_ptr<T> _get_resources(const std::string& file_path){
				auto res = _resources.find(file_path);

				if (res != _resources.end()){
					return res->second.get();
				}

				std::shared_ptr<T> new_res = _load(file_path);
				_resources.try_emplace(file_path, new_res);

				return new_res;
			}
		
		protected:
			virtual std::shared_ptr<T> _load(const std::string& file_path) = 0;

		private:
			std::unordered_map<std::string, std::shared_ptr<T>> _resources;
	};

	class TextureManager : public ResourceManager<Texture2D> {
		protected:
			std::shared_ptr<Texture2D> _load(const std::string& file_path) override {
				auto tex = std::shared_ptr<Texture2D>(
					new Texture2D(LoadTexture(file_path.c_str())),
					[](Texture2D* t){UnloadTexture(*t); delete t;}
				);

				return tex;
			}
	};

	class FontManager : public ResourceManager<Font> {
		protected:
			std::shared_ptr<Font> _load(const std::string& file_path) override {
				auto font = std::shared_ptr<Font>(
					new Font(LoadFont(file_path.c_str())),
					[](Font* f){UnloadFont(*f); delete f;}
				);

				return font;
			}
	};

	class SoundManager : public ResourceManager<Sound> {
		protected:
			std::shared_ptr<Sound> _load(const std::string& file_path) override {
				auto sound = std::shared_ptr<Sound>(
					new Sound(LoadSound(file_path.c_str())),
					[](Sound* s){UnloadSound(*s); delete s;}
				);

				return sound;
			}
	};

	class MusicManager : public ResourceManager<Music> {
		protected:
			std::shared_ptr<Music> _load(const std::string& file_path) override {
				auto music = std::shared_ptr<Music>(
					new Music(LoadMusicStream(file_path.c_str())),
					[](Music* m){UnloadMusicStream(*m); delete m;}
				);

				return music;
			}
	};
}
