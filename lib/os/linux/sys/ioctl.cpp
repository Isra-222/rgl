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
//ioctl.cpp
#include "rgl/os/sys/ioctl.h"
#include "rgl/os/interfaces/termibits.h"

using namespace rgl;

int sys::detail::raw_ioctl(rgl::uint64_t fd, rgl::uint64_t req, void* arg){
	long ret;

	__asm__ volatile (
		"syscall"
		: "=a" (ret)
		: "a" (16), //__NR_input_output_control
		  "D" (fd),
		  "S" (req),
		  "d" (arg)
		: "rcx", "r11", "memory"
	);

	return static_cast<int>(ret);	
}

sys::ioctl_request sys::ioctl_request::tcgets2      = sys::ioctl_request::io_read<sys::termios2, 'T', 0x2A>();
sys::ioctl_request sys::ioctl_request::tcsets2      = sys::ioctl_request::io_write<sys::termios2, 'T', 0x2B>();
sys::ioctl_request sys::ioctl_request::tcsetsw2     = sys::ioctl_request::io_write<sys::termios2, 'T', 0x2C>();
sys::ioctl_request sys::ioctl_request::tcsetsf2     = sys::ioctl_request::io_write<sys::termios2, 'T', 0x2D>();
sys::ioctl_request sys::ioctl_request::tiocgptn     = sys::ioctl_request::io_read<uint32_t, 'T', 0x30>();
sys::ioctl_request sys::ioctl_request::tiocsptlck   = sys::ioctl_request::io_write<int32_t, 'T', 0x31>();
sys::ioctl_request sys::ioctl_request::tiocgdev     = sys::ioctl_request::io_read<uint32_t, 'T', 0x32>();
sys::ioctl_request sys::ioctl_request::tiocsig      = sys::ioctl_request::io_write<int32_t, 'T', 0x36>();

sys::ioctl_request sys::ioctl_request::tiocgpkt     = sys::ioctl_request::io_read<int32_t, 'T', 0x38>();
sys::ioctl_request sys::ioctl_request::tiocgptlck   = sys::ioctl_request::io_read<int32_t, 'T', 0x39>();
sys::ioctl_request sys::ioctl_request::tiocgexcl    = sys::ioctl_request::io_read<int32_t, 'T', 0x40>();
sys::ioctl_request sys::ioctl_request::tiocgptpeer  = sys::ioctl_request::io_base<'T', 0x41>();

//It's not necesary to implement now
//sys::ioctl_request sys::ioctl_request::tiocgiso7816 = sys::ioctl_request::io_read<struct serial_iso7816, 'T', 0x42>();
//sys::ioctl_request sys::ioctl_request::tiocsiso7816 = sys::ioctl_request::io_read_write<struct serial_iso7816, 'T', 0x43>();