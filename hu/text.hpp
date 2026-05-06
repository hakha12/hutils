#pragma once

#include <string>
#include <memory>
#include <tuple>

#include <raylib.h>

namespace hu {
	class TextBox {
		public:
			TextBox() = default;

			void set_font(std::shared_ptr<Font> font){
				font = _font;
			}

			void set_text(const std::string& text, float size, float spacing){
				_text = text;
				_font_size = size;
				_font_spacing = spacing;
			}

			void set_position(float x, float y){
				_container.x = x;
				_container.y = y;
			}

			void set_animation_speed(float fps){
				if (fps <= 0.0f){
					_frame_time = 0.0f;
					_visible_char = TextLength(_text.c_str());

					return;
				}

				_frame_time = 1/fps;
				reset_text_animation();
			}

			void reset_text_animation(){
				_visible_char = 0;
				_elapsed_time = 0.0f;
			}

			void finish_animation(){
				_visible_char = TextLength(_text.c_str());
			}

			void render(){
				DrawRectangleRec(_container,_container_color);

				_update_animation();
				_render_wrap_text();

			}

		private:
			void _update_animation(){
				if (_frame_time == 0.0f) return;

				_elapsed_time += GetFrameTime();

				while (_elapsed_time >= _frame_time){
					_add_visible_char();
					_elapsed_time -= _frame_time;
				}
			}

			void _add_visible_char(){
				int total = TextLength(_text.c_str());

				if (_visible_char < total) _visible_char++;
			}

			void _render_wrap_text(){
				Rectangle render_area = {_container.x + 10, _container.y + 10, _container.width - 20, _container.height - 20};
				int length = TextLength(_text.c_str());

				float scale = _font_size/(float)_font->baseSize;
				float x = 0.0f;
				float y = 0.0f;

				int current_visible = 0;

				for (int i = 0; i < length && current_visible < _visible_char; i++){
					int byte_count = 0;
					int codepoint = GetCodepoint(&_text.c_str()[i], &byte_count);
					int index = GetGlyphIndex(*_font, codepoint);

					if (codepoint == 0x3f) byte_count = 1;
					i += byte_count - 1;

					float glyph_width = 0.0f;

					if (codepoint != '\n'){
						glyph_width = (_font->glyphs[index].advanceX == 0) ? _font->recs[index].width * scale : _font->glyphs[index].advanceX * scale;
						glyph_width += _font_spacing;
					}

					if (codepoint == '\n'){
						y += (_font->baseSize + _font->baseSize / 2.0f) * scale;
						x = 0;
						current_visible++;
						continue;
					}

					if ((x + glyph_width) > render_area.width){
						y += (_font->baseSize + _font->baseSize / 2.0f) * scale;
						x = 0;						
					}

					if ((y + _font->baseSize * scale) > render_area.height){
						break;
					}

					if (codepoint != ' ' && codepoint != '\t'){
						Vector2 position = {render_area.x + x, render_area.y + y};
						DrawTextCodepoint(*_font, codepoint, position, _font_size, _font_color);
					}

					x += glyph_width;
					current_visible++;
				}
			}

			std::string _text = "default";
			std::shared_ptr<Font> _font;
			Rectangle _container;
			Color _font_color = BLACK;
			Color _container_color = WHITE;

			float _font_size = 20.0f;
			float _font_spacing = 20.0f;

			float _frame_time = 0.0f;
			float _elapsed_time = 0.0f;
			unsigned int _frame_counter = 0;
			unsigned int _visible_char = TextLength(_text.c_str());

			bool _has_background = false;
	};
}
