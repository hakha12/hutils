#pragma once

#include <string>
#include <vector>

#include <raylib.h>
#include <raymath.h>     // Required for: Vector2Clamp()

#define MAX(a, b) ((a)>(b)? (a) : (b))
#define MIN(a, b) ((a)<(b)? (a) : (b))

namespace hu {
	class Window {
		public:
			Window(int w = 854, int h = 480, const std::string& name = "default", unsigned int fps = 60){
				_init(w, h, name, fps);
			}

			~Window(){
				UnloadRenderTexture(_target);
				CloseAudioDevice();
				CloseWindow();
			}

			const int& get_internal_width(){
				return _internal_width;
			}

			const int& get_internal_height(){
				return _internal_height;
			}

			const Vector2& get_mouse_pos(){
				return _virtual_mouse;
			}

			void begin_render(){
				BeginTextureMode(_target);
				ClearBackground(WHITE);
			}

			void end_render(){
				EndTextureMode();

				BeginDrawing();
				ClearBackground(BLACK);
				DrawTexturePro(_target.texture, (Rectangle){ 0.0f, 0.0f, (float)_target.texture.width, (float)-_target.texture.height },
                           	  (Rectangle){ (GetScreenWidth() - ((float)_internal_width*_window_scale))*0.5f, 
							  (GetScreenHeight() - ((float)_internal_height*_window_scale))*0.5f,
                           	  (float)_internal_width*_window_scale, (float)_internal_height*_window_scale }, (Vector2){ 0, 0 }, 0.0f, WHITE);
				
				EndDrawing();

				_update_scaling();
			}
		
		private:
			void _init(int w, int h, const std::string& name, unsigned int fps){
				SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_VSYNC_HINT);
				InitWindow(w, h, name.c_str());
    			SetWindowMinSize(320, 240);
				SetTargetFPS(fps);

				InitAudioDevice();

				_target = LoadRenderTexture(_internal_width, _internal_height);
				SetTextureFilter(_target.texture, TEXTURE_FILTER_BILINEAR);

				_update_scaling();
			}

			void _update_scaling(){
				_window_scale = MIN((float)GetScreenWidth()/_internal_width, (float)GetScreenHeight()/_internal_height);

				Vector2 mouse = GetMousePosition();

        		_virtual_mouse.x = (mouse.x - (GetScreenWidth() - (_internal_width*_window_scale))*0.5f)/_window_scale;
        		_virtual_mouse.y = (mouse.y - (GetScreenHeight() - (_internal_height*_window_scale))*0.5f)/_window_scale;
        		_virtual_mouse = Vector2Clamp(_virtual_mouse, (Vector2){ 0, 0 }, (Vector2){ (float)_internal_width, (float)_internal_height });

        		// Apply the same transformation as the virtual mouse to the real mouse (i.e. to work with raygui)
       		 	SetMouseOffset(-(GetScreenWidth() - (_internal_width*_window_scale))*0.5f, -(GetScreenHeight() - (_internal_height*_window_scale))*0.5f);
        		SetMouseScale(1/_window_scale, 1/_window_scale);
			}

			RenderTexture2D _target = {};
			Vector2 _virtual_mouse = {};
			int _internal_width = 1920;
			int _internal_height = 1080;
			float _window_scale = 1.0f; 
	};



}