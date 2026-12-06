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

//traits
#pragma once

namespace rgl {

    template<typename T, T v>
    struct integral_constant {
        static constexpr T value = v;
        using value_type = T;
        using type = integral_constant<T, v>;
    };

    using true_type  = integral_constant<bool, true>;
    using false_type = integral_constant<bool, false>;

    template<typename T, typename U>
    struct is_same : false_type {};

    template<typename T>
    struct is_same<T, T> : true_type {};

    template<typename T, typename U>
    inline constexpr bool is_same_v = is_same<T, U>::value;

    template<typename T> struct remove_reference { using type = T; };
    template<typename T> struct remove_reference<T&> { using type = T; };
    template<typename T> struct remove_reference<T&&> { using type = T; };
    template<typename T>
    using remove_reference_t = typename remove_reference<T>::type;

    template<typename T> struct remove_const { using type = T; };
    template<typename T> struct remove_const<const T> { using type = T; };
    template<typename T> using remove_const_t = typename remove_const<T>::type;

    template<typename T> struct remove_volatile { using type = T; };
    template<typename T> struct remove_volatile<volatile T> { using type = T; };
    template<typename T> using remove_volatile_t = typename remove_volatile<T>::type;

    template<typename T>
    struct remove_cv {
        using type = typename remove_volatile<typename remove_const<T>::type>::type;
    };
    template<typename T> using remove_cv_t = typename remove_cv<T>::type;

    template<typename T> struct remove_cvref { using type = typename remove_cv<typename remove_reference<T>::type>::type; };
    template<typename T> using remove_cvref_t = typename remove_cvref<T>::type;


    template<typename B, typename D>
    struct is_base_of {
        static char test(const B*);
        static long test(...);
        static constexpr bool value = sizeof(test((D*)0)) == sizeof(char);
    };

    template<typename T, typename U>
    inline constexpr bool is_base_of_v = is_base_of<T, U>::value;

    template<bool B, typename T = void> struct enable_if {};
    template<typename T> struct enable_if<true, T> { using type = T; };
    template<bool B, typename T = void> using enable_if_t = typename enable_if<B, T>::type;

    template<typename T>
    struct is_default_constructible {
        template<typename U, typename = decltype(U())>
        static true_type test(int);
        template<typename>
        static false_type test(...);
        
        static constexpr bool value = decltype(test<T>(0))::value;
    };

    template<typename T>
    inline constexpr bool is_default_constructible_v = is_default_constructible<T>::value;

    template<typename T> struct is_arithmetic : false_type {};
    template<> struct is_arithmetic<bool> : true_type {};
    template<> struct is_arithmetic<char> : true_type {};
    template<> struct is_arithmetic<signed char> : true_type {};
    template<> struct is_arithmetic<unsigned char> : true_type {};
    template<> struct is_arithmetic<short> : true_type {};
    template<> struct is_arithmetic<unsigned short> : true_type {};
    template<> struct is_arithmetic<int> : true_type {};
    template<> struct is_arithmetic<unsigned int> : true_type {};
    template<> struct is_arithmetic<long> : true_type {};
    template<> struct is_arithmetic<unsigned long> : true_type {};
    template<> struct is_arithmetic<long long> : true_type {};
    template<> struct is_arithmetic<unsigned long long> : true_type {};
    template<> struct is_arithmetic<float> : true_type {};
    template<> struct is_arithmetic<double> : true_type {};
    template<> struct is_arithmetic<long double> : true_type {};
    template<typename T>
    inline constexpr bool is_arithmetic_v = is_arithmetic<remove_cv_t<T>>::value;

    template<typename T> struct is_pointer : false_type {};
    template<typename T> struct is_pointer<T*> : true_type {};
    template<typename T>
    inline constexpr bool is_pointer_v = is_pointer<remove_cv_t<T>>::value;

    template<typename T>
    struct is_enum : integral_constant<bool, __is_enum(T)> {};
    template<typename T>
    inline constexpr bool is_enum_v = is_enum<T>::value;


    template<typename T>
    struct make_unsigned { using type = T; };
    template<> struct make_unsigned<char>           { using type = unsigned char; };
    template<> struct make_unsigned<signed char>    { using type = unsigned char; };
    template<> struct make_unsigned<short>          { using type = unsigned short; };
    template<> struct make_unsigned<int>            { using type = unsigned int; };
    template<> struct make_unsigned<long>           { using type = unsigned long; };
    template<> struct make_unsigned<long long>      { using type = unsigned long long; };
    template<typename T>
    using make_unsigned_t = typename make_unsigned<T>::type;

    template<typename T>
    struct make_signed { using type = T; };
    template<> struct make_signed<char>           { using type = unsigned char; };
    template<> struct make_signed<signed char>    { using type = unsigned char; };
    template<> struct make_signed<short>          { using type = unsigned short; };
    template<> struct make_signed<int>            { using type = unsigned int; };
    template<> struct make_signed<long>           { using type = unsigned long; };
    template<> struct make_signed<long long>      { using type = unsigned long long; };
    template<typename T>
    using make_signed_t = typename make_signed<T>::type;

    template<typename T>
    struct underlying_type {
        using type = __underlying_type(T);
    };
    template<typename T>
    using underlying_type_t = typename underlying_type<T>::type;

    template<typename T>
    struct is_signed{ static constexpr bool value = (T(-1) < T(0)); };
    template<typename T> inline constexpr bool is_signed_v = is_signed<T>::value;

    template<typename T>
    struct is_unsigned{ static constexpr bool value = (T(0) < T(-1)); };
    template<typename T> inline constexpr bool is_unsigned_v = is_unsigned<T>::value;

}//namespace rgl