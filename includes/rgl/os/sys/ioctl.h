/*
 * Regular Library (rgl)
 * Copyright (C) 2026 [Isra-222]
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 2.1 of the License, or (at your option) any later version.

 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Lesser General Public License for more details.

 * You should have received a copy of the GNU Lesser General Public
 * License along with this library; if not, see
 * <https://www.gnu.org/licenses/>.
*/
#ifndef RGL_SYS_IOCTL_H
#define RGL_SYS_IOCTL_H

#include "rgl/core/types.h"
#include "rgl/core/traits.h"
#include "rgl/os/interfaces/file_descriptor.h"

namespace rgl::sys {
	namespace detail {
		enum class ioc_dir : rgl::uint64_t {
			none = 0U,
			write = 1U,
			read = 2U
		};

		constexpr unsigned int ioc_nrbits   = 8;
	    constexpr unsigned int ioc_typebits = 8;
	    constexpr unsigned int ioc_sizebits = 14;
	    constexpr unsigned int ioc_dirbits  = 2;

	    constexpr unsigned int ioc_nrshift   = 0;
	    constexpr unsigned int ioc_typeshift = ioc_nrshift + ioc_nrbits;
	    constexpr unsigned int ioc_sizeshift = ioc_typeshift + ioc_typebits;
	    constexpr unsigned int ioc_dirshift  = ioc_sizeshift + ioc_sizebits;

	    template <typename T>
	    inline constexpr unsigned long make_ioc(ioc_dir dir, char type, unsigned int nr) {
	        return (static_cast<unsigned long>(dir)  << ioc_dirshift)  |
	               (static_cast<unsigned long>(type) << ioc_typeshift) |
	               (static_cast<unsigned long>(nr)   << ioc_nrshift)   |
	               (static_cast<unsigned long>(sizeof(T)) << ioc_sizeshift);
	    }

	    inline constexpr unsigned long make_ioc_no_size(ioc_dir dir, char type, unsigned int nr) {
	        return (static_cast<unsigned long>(dir)  << ioc_dirshift)  |
	               (static_cast<unsigned long>(type) << ioc_typeshift) |
	               (static_cast<unsigned long>(nr)   << ioc_nrshift);
    	}

    	int raw_ioctl(rgl::uint64_t fd, rgl::uint64_t req, void* arg);
	}// namespace detail

    class ioctl_request final {
        uint64_t value;

        struct internal_tag {};
        constexpr ioctl_request(uint64_t val, internal_tag) : value(val) {}
    public:
        template <char Type, unsigned int Nr>
        static constexpr ioctl_request io_base() {
            return ioctl_request(detail::make_ioc_no_size(detail::ioc_dir::none, Type, Nr), internal_tag{});
        }

        template <typename T, char Type, unsigned int Nr>
        static constexpr ioctl_request io_read() {
            return ioctl_request(detail::make_ioc<T>(detail::ioc_dir::read, Type, Nr), internal_tag{});
        }

        template <typename T, char Type, unsigned int Nr>
        static constexpr ioctl_request io_write() {
            return ioctl_request(detail::make_ioc<T>(detail::ioc_dir::write, Type, Nr), internal_tag{});
        }

        template <typename T, char Type, unsigned int Nr>
        static constexpr ioctl_request io_read_write() {
            constexpr auto dir = static_cast<detail::ioc_dir>(
                static_cast<unsigned long>(detail::ioc_dir::read) | 
                static_cast<unsigned long>(detail::ioc_dir::write)
            );
            return ioctl_request(detail::make_ioc<T>(dir, Type, Nr), internal_tag{});
        }

        enum basic : uint64_t {
            tcgets          = 0x5401,
            tcsets          = 0x5402,
            tcsetsw         = 0x5403,
            tcsetsf         = 0x5404,
            tcgeta          = 0x5405,
            tcseta          = 0x5406,
            tcsetaw         = 0x5407,
            tcsetaf         = 0x5408,
            tcsbrk          = 0x5409,
            tcxonlc         = 0x540A,
            tcflsh          = 0x540B,
            tiocexcl        = 0x540C,
            tiocnxcl        = 0x540D,
            tiocsctty       = 0x540E,
            tiocgpgrp       = 0x540F,
            tiocspgrp       = 0x5410,
            tiocoutq        = 0x5411,
            tiocsti         = 0x5412,
            tiocgwinsz      = 0x5413,
            tiocswinsz      = 0x5414,
            tiocmget        = 0x5415,
            tiocmbis        = 0x5416,
            tiocmbic        = 0x5417,
            tiocmset        = 0x5418,
            tiocgsoftcar    = 0x5419,
            tiocssoftcar    = 0x541A,
            fionread        = 0x541B,
            tiocinq         = fionread,
            tioclinux       = 0x541C,
            tioccons        = 0x541D,
            tiocgserial     = 0x541E,
            tiocsserial     = 0x541F,
            tiocpkt         = 0x5420,
            fionbio         = 0x5421,
            tiocnotty       = 0x5422,
            tiocsetd        = 0x5423,
            tiocgetd        = 0x5424,
            tcsbrkp         = 0x5425,   // Needed for POSIX tcsendbreak()
            tiocsbrk        = 0x5427,   // BSD compatibility
            tioccbrk        = 0x5428,   // BSD compatibility
            tiocgsid        = 0x5429,   // Return the session ID of FD
            tiocgrs485      = 0x542E,
            tcgetx          = 0x5432,   // SYS5 TCGETX compatibility
            tcsetx          = 0x5433,
            tcsetxf         = 0x5434,
            tcsetxw         = 0x5435,
            tiocvhangup     = 0x5437,
            fionclex        = 0x5450,
            fioclex         = 0x5451,
            fioasync        = 0x5452,
            tiocserconfig   = 0x5453,
            tiocsergwild    = 0x5454,
            tiocserswild    = 0x5455,
            tiocglcktrmios  = 0x5456,
            tiocslcktrmios  = 0x5457,
            tiocsergstruct  = 0x5458,   // For debugging only
            tiocsergetlsr   = 0x5459,   // Get line status register
            tiocsergetmulti = 0x545A,   // Get multiport config
            tiocsersetmulti = 0x545B,   // Set multiport config
            tiocmiwait      = 0x545C,   // wait for a change on serial input line(s)
            tiocgicount     = 0x545D,   // read serial port interrupt counts
            fioqsize        = 0x5460    // Hayes modem-specific ioctl value
        };

        template<typename T>
        requires is_same_v<T, basic>
        constexpr ioctl_request(T req) : value(static_cast<uint64_t>(req)) {}

        #define IOCTL_REQUEST(name) static ioctl_request name;
        #include "config/ioctl.h"
        #undef IOCTL_REQUEST

        constexpr uint64_t get() const { return value; }
    };

    template<typename T>
	int ioctl(file_descriptor fd, ioctl_request request, T& arg){ return detail::raw_ioctl(fd.get(), request.get(), static_cast<void*>(&arg)); }
	template <typename T>
    int ioctl(file_descriptor fd, ioctl_request request, T* arg) { return detail::raw_ioctl(fd.get(), request.get(), static_cast<void*>(arg)); }
    inline int ioctl(file_descriptor fd, ioctl_request request) { return detail::raw_ioctl(fd.get(), request.get(), nullptr); }
} // namespace rgl::sys
	
#endif