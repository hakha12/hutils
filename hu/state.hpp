#pragma once

#include <string>
#include <memory>
#include <list>
#include <unordered_map>

namespace hu {
	class State {
		public:
			State() = default;

			virtual ~State() = default;

			virtual void on_init() = 0;
			virtual void on_destroy() = 0;
			virtual void on_awake() = 0;
			virtual void on_sleep() = 0;

			virtual void update() = 0;
			virtual void late_update() = 0;
			virtual void render() = 0;

			void set_transparency(bool transparency){
				_transparency = transparency;
			}

			void set_transcendency(bool transcendency){
				_transcendency = transcendency;
			}

			const bool& is_transparent(){
				return _transparency;
			}

			const bool& is_transcendent(){
				return _transcendency;
			}
		
		private:
			bool _transparency = false;
			bool _transcendency = false;
	};

	class StateManager {
		public:
			StateManager() = default;
			~StateManager() = default;

			bool register_state(unsigned int state_id, std::shared_ptr<State> instance){
				if (_state_list.find(state_id) != _state_list.end()) return false;

				if (!_state_list.try_emplace(state_id, instance).second) return false;

				instance->on_init();

				return true;
			}

			bool add_state_to_current(unsigned int state_id){
				auto state = _state_list.find(state_id);

				if (state == _state_list.end()) return false;

				_current_state_list.push_back(std::make_pair(state_id, state->second));
				state->second->on_awake();

				return true;
			}

			bool set_state_only_current(unsigned int state_id){
				auto state = _state_list.find(state_id);

				if (state == _state_list.end()) return false;

				for (auto &s : _current_state_list){
					s.second->on_sleep();
				}

				_current_state_list.clear();
				
				return add_state_to_current(state_id);
			}

			void remove_state_from_current(unsigned int state_id){
				for (auto it = _current_state_list.begin(); it != _current_state_list.end();){
					if (it->first == state_id){
						it->second->on_sleep();

						it = _current_state_list.erase(it);
					} else {
						it++;
					}
				}
			}

			void update(){
				if (_current_state_list.empty()) return;

				if (_current_state_list.back().second->is_transcendent() == false || _current_state_list.size() == 1){
					_current_state_list.back().second->update();

					return;
				}

				auto it = _current_state_list.end();

				do {
					if (it->second->is_transcendent() == false) break;

					it--;
				} while (it != _current_state_list.begin());

				for (;it != _current_state_list.end(); it++){
					it->second->update();
				}

			}

			void late_update(){
				if (_current_state_list.empty()) return;

				if (_current_state_list.back().second->is_transcendent() == false || _current_state_list.size() == 1){
					_current_state_list.back().second->update();

					return;
				}

				auto it = _current_state_list.end();

				do {
					if (it->second->is_transcendent() == false) break;

					it--;
				} while (it != _current_state_list.begin());

				for (;it != _current_state_list.end(); it++){
					it->second->late_update();
				}
			}

			void render(){
				if (_current_state_list.empty()) return;

				if (_current_state_list.back().second->is_transparent() == false || _current_state_list.size() == 1){
					_current_state_list.back().second->render();

					return;
				}

				auto it = _current_state_list.end();

				do {
					if (it->second->is_transparent() == false) break;

					it--;
				} while (it != _current_state_list.begin());

				for (;it != _current_state_list.end(); it++){
					it->second->render();
				}
			}
		
		private:
			std::unordered_map<unsigned int, std::shared_ptr<State>> _state_list = {};
			std::list<std::pair<unsigned int, std::shared_ptr<State>>> _current_state_list = {};
	};
}