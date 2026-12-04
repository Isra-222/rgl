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

// filesystem.h
#pragma once

#include "config/rgl.h"
#include "rgl/string/string.h"
#include "rgl/os/dirent.h"

namespace rgl {
    namespace fs {
        
        RGL_SHARED bool exists(const rgl::string& path);
        RGL_SHARED bool is_regular_file(const rgl::string& path);
        RGL_SHARED bool is_directory(const rgl::string& path);
        RGL_SHARED size_t file_size(const rgl::string& path);
        
        struct RGL_SHARED directory_entry {
            rgl::string path_str;
            
            directory_entry(const rgl::string& full_path);
            rgl::string path() const;
        };
        
        class RGL_SHARED directory_iterator final {
            sys::DIR* dir_stream;
            sys::dirent* current_entry;
            rgl::string base_path;
            directory_entry cached_entry;
            
            void read_next();
            
        public:
            directory_iterator() : dir_stream(nullptr), current_entry(nullptr), cached_entry("") {}
            
            explicit directory_iterator(const rgl::string& path);
            
            directory_iterator(const directory_iterator&) = delete;
            directory_iterator& operator=(const directory_iterator&) = delete;
            
            directory_iterator(directory_iterator&& other)
             : dir_stream(other.dir_stream),  current_entry(other.current_entry), 
             base_path(move(other.base_path)),  cached_entry(move(other.cached_entry)) {
            
                other.dir_stream = nullptr;
                other.current_entry = nullptr;
            }

            directory_iterator& operator=(directory_iterator&& other);
            
            ~directory_iterator();
            
            const directory_entry& operator*() const { return cached_entry; }
            const directory_entry* operator->() const { return &cached_entry; }
            
            directory_iterator& operator++() { read_next(); return *this; }
            bool operator!=(const directory_iterator& other) const;
            
            const directory_iterator& begin() const { return *this; }
            directory_iterator end() const { return directory_iterator(); }
        };
        
        RGL_SHARED rgl::string get_filename(const rgl::string& path);
        
    } // namespace fs
} // namespace rgl