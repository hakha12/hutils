#pragma once

#include <raylib.h>

namespace hu {

	class Camera {
		public:
			Camera(float x = 0.0f, float y = 0.0f, float w = 1920.0f, float h = 1080.0f){
				_viewport = (Rectangle){x, y, w, h};
				_target = LoadRenderTexture(w, h);
			}

			~Camera(){
				UnloadRenderTexture(_target);
			}

			void set_target(float x, float y){
				_cam.target = (Vector2){x, y};
			}

			void set_rotation(float rotation){
				_cam.rotation = rotation;
			}

			void set_zoom(float scale){
				_cam.zoom = scale;
			}

			void set_offset(float x, float y){
				_cam.offset = (Vector2){x, y};
			}

			void enter_camera(){
				BeginTextureMode(_target);
				ClearBackground(WHITE);

				BeginMode2D(_cam);
			}

			void exit_camera(){
				EndMode2D();
				EndTextureMode();
			}

			void render(){
				DrawTextureRec(_target.texture, _viewport, (Vector2){_viewport.x, _viewport.y}, WHITE);
			}
		
		private:
			RenderTexture2D _target = {};
			Camera2D _cam = {};
			Rectangle _viewport = (Rectangle){0, 0, 1920, 1080};
	};

};