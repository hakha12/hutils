#pragma once

#include <string>
#include <memory>

#include <raylib.h>

namespace hu {
	class Animation;

	class Sprite {
		friend class Animation;

		public:
			Sprite() = default;	
			
			~Sprite() = default;

			void set_texture(std::shared_ptr<Texture2D> texture){
				_texture = texture;
				set_source_rect(0, 0, _texture->width, _texture->height);
				_dest = (Rectangle){0, 0, (float)_texture->width, (float)_texture->height};
			}

			void set_position(float x, float y){
				_dest.x = x;
				_dest.y = y;
			}

			void set_size(float w, float h){
				_dest.width = w;
				_dest.height = h;
			}

			void set_source_rect(float x, float y, float w, float h){
				_src = (Rectangle){x, y, w, h};
			}

			bool is_sprite_collide(Sprite& sprite){
				return CheckCollisionRecs(_dest, sprite._dest);
			}

			bool is_rec_collide(Rectangle& rec){
				return CheckCollisionRecs(_dest, rec);
			}

			void render(){
				DrawTexturePro(*_texture, _src, _dest, {0, 0}, _rotation, WHITE);
			}

		private:
			std::shared_ptr<Texture2D> _texture;
			Rectangle _src = {};
			Rectangle _dest = {};
			float _rotation = 0.0f;
	};

	class Animation {
		public:
			Animation(){}

			Animation(Sprite& sprite, float w, float h){
				set_sprite_sheet(sprite, w, h);
			}

			void set_frame_row(unsigned int row){
				_frame_row = row;
			}

			void set_start_end_frame(unsigned int start, unsigned int end){
				_start_frame = start;
				_end_frame = end;
			}

			void set_sprite_sheet(Sprite& sprite, float w, float h){
				_sprite = &sprite;
				_sprite_size = (Vector2){w, h};

				_crop_sprite();
			}

			void set_speed(float fps){
				_frame_time = 1.0f / fps;
			}

			void play(){
				if (_is_finished == true) reset();

				_is_playing = true;
			}

			void pause(){
				_is_playing = false;
			}

			void stop(){
				_is_playing = false;
				
				reset();
			}

			void reset(){
				_current_frame = _start_frame;
				_elapsed_time = 0.0f;
				_is_finished = false;

				_crop_sprite();
			}

			void set_looping(bool is_looping){
				_is_looping = is_looping;
			}

			bool is_finished(){
				return _is_finished;
			}

			void update(){
				if (_is_playing == false) return;

				_elapsed_time += GetFrameTime();

				while (_elapsed_time >= _frame_time) {
    				_advance_frame();
    				_elapsed_time -= _frame_time;
				}

				_crop_sprite();
			}

		private:
			void _advance_frame(){
				_current_frame++;

				if (_current_frame <= _end_frame) return;

				if (_is_looping == true) {
					_current_frame = _start_frame;
				} else {
					_current_frame = _end_frame;
					_is_finished = true;
					_is_playing = false;
				}
			}

			void _crop_sprite(){
				float x = _current_frame * _sprite_size.x;
				float y = _frame_row * _sprite_size.y;

				_sprite->_src = (Rectangle){x, y, (float)_sprite_size.x, (float)_sprite_size.y};
			}

			Sprite* _sprite = nullptr;
			Vector2 _sprite_size = {0, 0};

			unsigned int _frame_row = 0;

			unsigned int _current_frame = 0;
			unsigned int _start_frame = 0;
			unsigned int _end_frame = 0;

			float _frame_time = 0.0f;
			float _elapsed_time = 0.0f;

			bool _is_looping = false;
			bool _is_playing = false;

			bool _is_finished = false;
	};
}