/*
- Regular Library (rgl)
- Copyright (C) 2026 [Isra-222]
 *
- This library is free software; you can redistribute it and/or
- modify it under the terms of the GNU Lesser General Public
- License as published by the Free Software Foundation; either
- version 2.1 of the License, or (at your option) any later version.

- This library is distributed in the hope that it will be useful,
- but WITHOUT ANY WARRANTY; without even the implied warranty of
- MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
- Lesser General Public License for more details.

- You should have received a copy of the GNU Lesser General Public
- License along with this library; if not, see
- <https://www.gnu.org/licenses/>.
*/
//termibits.h
#pragma once

#include "rgl/core/types.h"

namespace rgl::sys {
    using cc_t = unsigned char;
    using speed_t = unsigned int;
    using tcflag_t = unsigned int;

    inline constexpr size_t NCCS = 19;

	enum class cc_index : size_t {
        vintr    = 0,
        vquit    = 1,
        verase   = 2,
        vkill    = 3,
        veof     = 4,
        vtime    = 5,
        vmin     = 6,
        vswtc    = 7,
        vstart   = 8,
        vstop    = 9,
        vsusp    = 10,
        veol     = 11,
        vreprint = 12,
        vdiscard = 13,
        vwerase  = 14,
        vlnext   = 15,
        veol2    = 16
    };

    enum class iflag : tcflag_t {
        iuclc   = 0x0200,
        ixon    = 0x0400,
        ixoff   = 0x1000,
        imaxbel = 0x2000,
        iutf8   = 0x4000
    };

    enum class oflag : tcflag_t {
        olcuc  = 0x00002,
        onlcr  = 0x00004,
        nldly  = 0x00100,
        nl0    = 0x00000,
        nl1    = 0x00100,
        crdly  = 0x00600,
        cr0    = 0x00000,
        cr1    = 0x00200,
        cr2    = 0x00400,
        cr3    = 0x00600,
        tabdly = 0x01800,
        tab0   = 0x00000,
        tab1   = 0x00800,
        tab2   = 0x01000,
        tab3   = 0x01800,
        xtabs  = 0x01800,
        bsdly  = 0x02000,
        bs0    = 0x00000,
        bs1    = 0x02000,
        vtdly  = 0x04000,
        vt0    = 0x00000,
        vt1    = 0x04000,
        ffdly  = 0x08000,
        ff0    = 0x00000,
        ff1    = 0x08000
    };

    enum class cflag : tcflag_t {
        cbaud    = 0x0000100f,
        csize    = 0x00000030,
        cs5      = 0x00000000,
        cs6      = 0x00000010,
        cs7      = 0x00000020,
        cs8      = 0x00000030,
        cstopb   = 0x00000040,
        cread    = 0x00000080,
        parenb   = 0x00000100,
        parodd   = 0x00000200,
        hupcl    = 0x00000400,
        clocal   = 0x00000800,
        cbaudex  = 0x00001000,
        bother   = 0x00001000,
        b57600   = 0x00001001,
        b115200  = 0x00001002,
        b230400  = 0x00001003,
        b460800  = 0x00001004,
        b500000  = 0x00001005,
        b576000  = 0x00001006,
        b921600  = 0x00001007,
        b1000000 = 0x00001008,
        b1152000 = 0x00001009,
        b1500000 = 0x0000100a,
        b2000000 = 0x0000100b,
        b2500000 = 0x0000100c,
        b3000000 = 0x0000100d,
        b3500000 = 0x0000100e,
        b4000000 = 0x0000100f,
        cibaud   = 0x100f0000
    };

    enum class lflag : tcflag_t {
        isig    = 0x00001,
        icanon  = 0x00002,
        xcase   = 0x00004,
        echo    = 0x00008,
        echoe   = 0x00010,
        echok   = 0x00020,
        echonl  = 0x00040,
        noflsh  = 0x00080,
        tostop  = 0x00100,
        echoctl = 0x00200,
        echoprt = 0x00400,
        echoke  = 0x00800,
        flusho  = 0x01000,
        pendin  = 0x04000,
        iexten  = 0x08000,
        extproc = 0x10000
    };

    enum class tcsetattr_action : int {
        tcsanow   = 0,
        tcsadrain = 1,
        tcsaflush = 2
    };

    struct termios {
        iflag c_iflag;          /* input mode flags */
        oflag c_oflag;          /* output mode flags */
        cflag c_cflag;          /* control mode flags */
        lflag c_lflag;          /* local mode flags */
        cc_t c_line;            /* line discipline */
        cc_t c_cc[NCCS];        /* control characters */
    };

    struct termios2 {
        iflag c_iflag;          /* input mode flags */
        oflag c_oflag;          /* output mode flags */
        cflag c_cflag;          /* control mode flags */
        lflag c_lflag;          /* local mode flags */
        cc_t c_line;            /* line discipline */
        cc_t c_cc[NCCS];        /* control characters */
        speed_t c_ispeed;       /* input speed */
        speed_t c_ospeed;       /* output speed */
    };

    struct ktermios {
        iflag c_iflag;          /* input mode flags */
        oflag c_oflag;          /* output mode flags */
        cflag c_cflag;          /* control mode flags */
        lflag c_lflag;          /* local mode flags */
        cc_t c_line;            /* line discipline */
        cc_t c_cc[NCCS];        /* control characters */
        speed_t c_ispeed;       /* input speed */
        speed_t c_ospeed;       /* output speed */
    };

} // namespace rgl::sys