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
#ifndef RGL_OS_FCNTL_H
#define RGL_OS_FCNTL_H

#include "rgl/core/types.h"
#include "rgl/os/unistd.h"

namespace rgl::sys{
    enum class file_f : int {
        rdonly      = 0,
        wronly      = (1 << 0),
        rdwr        = (1 << 1),
        creat       = (1 << 6),  // O_CREAT 
        excl        = (1 << 7),  // O_EXCL
        noctty      = (1 << 8),  // O_NOCTTY
        trunc       = (1 << 9),  // O_TRUNC
        append      = (1 << 10), // O_APPEND
        nonblock    = (1 << 11), // O_NONBLOCK / O_NDELAY
        dsync       = (1 << 12), // O_DSYNC
        fasync      = (1 << 13), // FASYNC
        direct      = (1 << 14), // O_DIRECT
        largefile   = (1 << 15), // O_LARGEFILE
        directory   = (1 << 16), // O_DIRECTORY
        nofollow    = (1 << 17), // O_NOFOLLOW
        noatime     = (1 << 18), // O_NOATIME
        cloexec     = (1 << 19), // O_CLOEXEC
        sync        = ((1 << 20) | (1 << 12)), // O_SYNC (__O_SYNC | O_DSYNC)
        path        = (1 << 21), // O_PATH
        tmpfile     = ((1 << 22) | (1 << 16)), // O_TMPFILE (__O_TMPFILE | O_DIRECTORY)
        emptypath   = (1 << 26)  // O_EMPTYPATH
    };
    inline constexpr file_f operator|(file_f a, file_f b) noexcept { return static_cast<file_f>(static_cast<int>(a) | static_cast<int>(b)); }
    inline constexpr file_f& operator|=(file_f& a, file_f b) noexcept { a = a | b; return a; }

    inline constexpr file_f operator&(file_f a, file_f b) noexcept { return static_cast<file_f>(static_cast<int>(a) & static_cast<int>(b)); }
    inline constexpr file_f& operator&=(file_f& a, file_f b) noexcept { a = a & b; return a; }

    enum class file_perm : int {
        none        = 0,   
        owner_read  = 0400,
        owner_write = 0200,
        owner_exec  = 0100,
        
        group_read  = 0040,
        group_write = 0020,
        group_exec  = 0010,
        
        others_read = 0004,
        others_write= 0002,
        others_exec = 0001,
    
        defaults    = 0666,
        standard    = 0644,
        private_file= 0600
    };
    inline constexpr file_perm operator|(file_perm a, file_perm b) noexcept 
    { return static_cast<file_perm>(static_cast<int>(a) | static_cast<int>(b)); }
    inline constexpr file_perm& operator|=(file_perm& a, file_perm b) noexcept { a = a | b; return a; }
    
    inline constexpr file_perm operator&(file_perm a, file_perm b) noexcept 
    { return static_cast<file_perm>(static_cast<int>(a) & static_cast<int>(b)); }
    inline constexpr file_perm& operator&=(file_perm& a, file_perm b) noexcept { a = a & b; return a; }

    file_descriptor open(const char* filename, file_f flags, file_perm mode = file_perm::none);

}// namespace rgl::sys

#endif