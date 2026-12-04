#include "rgl/memory/regular/manager.h"
#include "rgl/memory/thread/stack_global.h"

namespace rgl{
	namespace internal{
		template <size_t MaxSize>
		constexpr LutWrapper<MaxSize> generate_size_lut() {
		   LutWrapper<MaxSize> wrapper{};
		    for (size_t bytes = 0; bytes <= MaxSize; ++bytes) {
		        size_t selected_class = 0;
		        for (size_t i = 0; i < NumClasses; ++i) {
		            if (SizeList[i] >= bytes) {
		                selected_class = i;
		                break;
		            }
		        }
		        wrapper.data[bytes] = static_cast<uint8_t>(selected_class);
		    }
		    return wrapper;
		}
		RGL_SHARED const LutWrapper<MaxAllocSize> SizeLutWrapper = generate_size_lut<MaxAllocSize>();
		RGL_SHARED const uint8_t* Lut = SizeLutWrapper.data;

		RGL_SHARED thread_global GLOBAL_CENTRAL_CACHE;
		RGL_SHARED stack_global GLOBAL_STACK_CACHE;
	}//namespace internal

}//namespace rgl

