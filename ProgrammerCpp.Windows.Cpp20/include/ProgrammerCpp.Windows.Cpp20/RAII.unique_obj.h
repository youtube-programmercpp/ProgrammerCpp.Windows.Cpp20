// 【C++20】Windows APIハンドル自動クローズの最強クラスを作りました https://youtu.be/mFDy9sgzhp4 
#pragma once
#include <Windows.h>
#include <type_traits>
#include <utility>
namespace ProgrammerCpp::Windows {
	namespace RAII {
		template<typename F            >struct  is_typical_deleter                : std::false_type {                   };
		template<typename R, typename A>struct  is_typical_deleter<R(WINAPI*)(A)> : std::true_type  { typedef A object; };
		template<typename T            >concept    typical_deleter                = is_typical_deleter<T>::value;
		template
		< typical_deleter auto                          deleter               
		, is_typical_deleter<decltype(deleter)>::object invalid      = nullptr
		, typename                                      pointer_type = is_typical_deleter<decltype(deleter)>::object
		>
		class unique_obj {
			typedef is_typical_deleter<decltype(deleter)>::object object ;
			typedef pointer_type                                  pointer;
			pointer obj;
		public:
			~unique_obj()
			{
				if (obj == invalid)
					return;
				else {
					deleter(object(obj));
					return;
				}
			}
			unique_obj() noexcept
				: obj{pointer(invalid)}
			{
			}
			unique_obj(pointer const obj) noexcept
				: obj{obj}
			{
			}
			unique_obj(unique_obj&& r) noexcept
				: obj{ r.obj }
			{
				r.obj = invalid;
			}
			unique_obj& operator=(unique_obj&& r) noexcept
			{
				reset(r.release());
				return *this;
			}
			explicit operator bool() const noexcept
			{
				return !(obj == invalid);
			}
			void reset(pointer new_obj = invalid) noexcept
			{
				const auto old_obj = std::exchange(obj, std::move(new_obj));
				if (!(old_obj == invalid))
					deleter(object(old_obj));
			}
			pointer get() const noexcept
			{
				return obj;
			}
			pointer& out_ref() noexcept
			{
				reset();
				return obj;
			}
			pointer release() noexcept
			{
				const auto retval = obj;
				obj = invalid;
				return retval;
			}
		};
		template<HANDLE invalid>using CloseHandle = unique_obj<::CloseHandle                , invalid             >;
		using FindClose                           = unique_obj<::FindClose                  , INVALID_HANDLE_VALUE>;
		using FindCloseChangeNotification         = unique_obj<::FindCloseChangeNotification, INVALID_HANDLE_VALUE>;
#ifdef INADDR_ANY
		using closesocket                         = unique_obj<::closesocket                , INVALID_SOCKET      >;
#endif
	}
}
