#pragma once

#include <string>
#include <functional>
#include <unordered_map>

namespace hu {
	using callback_container = std::unordered_map<std::string, std::function<void()>>;

	class EventManager {
		public:
			EventManager() = default;
			
			bool add_event(unsigned int event_id){
				callback_container callback_list = {};
				
				return _event_list.try_emplace(event_id, callback_list).second;
			}

			template <class T>
			bool add_callback(unsigned int event_id, const std::string& callback_name, void(T::*callback_func)(), T* callback_owner){
				auto event = _event_list.find(event_id);

				if (event == _event_list.end()){
					return false;
				}

				auto callback = [callback_func, callback_owner](){(callback_owner->*callback_func)();};

				return event->second.try_emplace(callback_name, callback).second;
			}

			void remove_callback(unsigned int event_id, const std::string& callback_name){
				auto event = _event_list.find(event_id);

				if (event == _event_list.end()){
					return;
				}

				event->second.erase(callback_name);
			}

			void trigger_event(unsigned int event_id){
				auto event = _event_list.find(event_id);

				if (event == _event_list.end()){
					return;
				}

				for (auto& [key, value] : event->second){
					value();
				}
			}
		
		private:
			std::unordered_map<unsigned int, callback_container> _event_list = {};
	};

}