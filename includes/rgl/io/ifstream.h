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

//ifstream
#pragma once

#include "config/rgl.h"
#include "rgl/core/types.h"
#include "rgl/string/string_view.h"

namespace rgl {
    class string;
    
    class RGL_SHARED ifstream final {
        void* data_ptr = nullptr;
        size_t file_size = 0;
        size_t cursor = 0;
    public:
        ifstream() : data_ptr(nullptr), file_size(0), cursor(0) {}
        ifstream(string_view path) { open(path); }

        ~ifstream() { close(); }

        ifstream(const ifstream&) = delete;
        ifstream& operator=(const ifstream&) = delete;
        
        ifstream(ifstream&& other) noexcept;
        ifstream& operator=(ifstream&& other) noexcept;

        void close();

        char peek() const { return (cursor < file_size && data_ptr) ? static_cast<const char*>(data_ptr)[cursor] : '\0'; }
        void advance() {  if (cursor < file_size) cursor++; }
        bool isAtEnd() const {  return cursor >= file_size;  }
        
        void open(string_view path);
        
        bool is_open() const;
        const void* data() const { return data_ptr; }
        size_t size() const { return file_size; }
    };

    RGL_SHARED bool getline(ifstream& stream, string& line);
}