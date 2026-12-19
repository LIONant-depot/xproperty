#ifndef XCORE_PROPERTIES_H
#define XCORE_PROPERTIES_H
#pragma once

#ifdef XPROPERTY_IMGUI_INSPECTOR_H
    #error "Please include dependencies/xproperty/xcore/my_properties.h before the imgui inspector"
#endif

#ifdef XPROPERTY_XCORE_SERIALIZER_H
    #error "Please include dependencies/xproperty/xcore/my_properties.h before the property_sprop_xtextfile_serializer.h"
#endif 

// Tell the IMGUID Inspector, and the serializer to ignore the default properties and use the current file
#define MY_PROPERTIES_H

// ------------------------------------------------------------------------------
// This header file is a convinient way to centralize the standard properties
// that will be use commonly in xcore. If you are looking for examples or
// tutorials look into the example directory.
// ------------------------------------------------------------------------------
#pragma once
#include<string>
#include <charconv>
#include <cstdlib>
#include <cstring>
#include<string_view>
#include<vector>
#include<map>
#include<unordered_map>
#include<memory>
#include<array>

#include "dependencies/xresource_guid/source/xresource_guid.h"      // because of xresource::guid_full
#include "dependencies/xmath/source/xmath.h"

// ------------------------------------------------------------------------------
// USER PRE-CONFIGURATION
// ------------------------------------------------------------------------------
namespace xproperty::settings
{
    // Here are a bunch of useful tools to help us configure xproperty. 
    namespace details
    {
        constexpr auto force_minimum_case_alignment = 16;

        // This is the structure which is align and as big as our worse alignment and worse size
        template< typename...T >
        struct alignas(force_minimum_case_alignment) atomic_type_worse_alignment_and_memory
        {
            alignas(std::max({ alignof(T)... })) std::uint8_t m_Data[std::max({ sizeof(T)... })];
        };
    }

    using data_memory = details::atomic_type_worse_alignment_and_memory
        < std::string
        , std::wstring      
        , std::size_t       
        , std::uint64_t
        , xresource::full_guid
        >;

    using iterator_memory = details::atomic_type_worse_alignment_and_memory
        < std::vector<data_memory>::iterator
        , std::map<std::string, data_memory>::iterator
        , std::uint64_t 
        , std::array<char, 4>
        , xresource::full_guid
        >;
}

// ------------------------------------------------------------------------------
// ADDING THE ACTUAL LIBRARY
// ------------------------------------------------------------------------------

#include "dependencies/xproperty/source/xproperty.h"
#include "dependencies/xproperty/source/sprop/property_sprop_container.h"

// ------------------------------------------------------------------------------
// POST-MEMORY-CONFIGURATION
// ------------------------------------------------------------------------------
namespace xproperty::settings
{
    struct context
    {
    };
}

//
// ATOMIC TYPES
//
namespace xproperty::settings
{
    template<>
    struct var_type<std::int64_t> : var_defaults<"s64", std::int64_t >
    {
        constexpr static inline char ctype_v                = 'D';
        constexpr static inline auto serialization_type_v   = "D";
        template< typename T, auto CRC_V >
        constexpr static auto XCoreTextFile(T& FileStream, ::xproperty::any& Any)
        {
            if (Any.m_pType == nullptr || Any.m_pType->m_GUID != guid_v) Any.Reset<std::int64_t>();
            return FileStream.Field(CRC_V, "Value:?", Any.get<std::int64_t>());
        }
    };

    template<>
    struct var_type<std::uint64_t> : var_defaults<"u64", std::uint64_t >
    {
        constexpr static inline char ctype_v                = 'G';
        constexpr static inline auto serialization_type_v   = "G";
        template< typename T, auto CRC_V >
        constexpr static auto XCoreTextFile(T& FileStream, ::xproperty::any& Any)
        {
            if (Any.m_pType == nullptr || Any.m_pType->m_GUID != guid_v) Any.Reset<std::uint64_t>();
            return FileStream.Field(CRC_V, "Value:?", Any.get<std::uint64_t>());
        }
    };

    template<>
    struct var_type<std::int32_t> : var_defaults<"s32", std::int32_t >
    {
        constexpr static inline char ctype_v                = 'd';
        constexpr static inline auto serialization_type_v   = "d";
        template< typename T, auto CRC_V >
        constexpr static auto XCoreTextFile(T& FileStream, ::xproperty::any& Any)
        {
            if (Any.m_pType == nullptr || Any.m_pType->m_GUID != guid_v) Any.Reset<std::int32_t>();
            return FileStream.Field(CRC_V, "Value:?", Any.get<std::int32_t>());
        }
    };

    template<>
    struct var_type<std::uint32_t> : var_defaults<"u32", std::uint32_t >
    {
        constexpr static inline char ctype_v                = 'g';
        constexpr static inline auto serialization_type_v   = "g";
        template< typename T, auto CRC_V >
        constexpr static auto XCoreTextFile(T& FileStream, ::xproperty::any& Any)
        {
            if (Any.m_pType == nullptr || Any.m_pType->m_GUID != guid_v) Any.Reset<std::uint32_t>();
            return FileStream.Field(CRC_V, "Value:?", Any.get<std::uint32_t>());
        }
    };

    template<>
    struct var_type<std::int16_t> : var_defaults<"s16", std::int16_t >
    {
        constexpr static inline char ctype_v                = 'C';
        constexpr static inline auto serialization_type_v   = "C";
        template< typename T, auto CRC_V >
        constexpr static auto XCoreTextFile(T& FileStream, ::xproperty::any& Any)
        {
            if (Any.m_pType == nullptr || Any.m_pType->m_GUID != guid_v) Any.Reset<std::int16_t>();
            return FileStream.Field(CRC_V, "Value:?", Any.get<std::int16_t>());
        }
    };

    template<>
    struct var_type<std::uint16_t> : var_defaults<"u16", std::uint16_t >
    {
        constexpr static inline char ctype_v                = 'H';
        constexpr static inline auto serialization_type_v   = "H";
        template< typename T, auto CRC_V >
        constexpr static auto XCoreTextFile(T& FileStream, ::xproperty::any& Any)
        {
            if (Any.m_pType == nullptr || Any.m_pType->m_GUID != guid_v) Any.Reset<std::uint16_t>();
            return FileStream.Field(CRC_V, "Value:?", Any.get<std::uint16_t>());
        }
    };

    template<>
    struct var_type<std::int8_t> : var_defaults<"s8", std::int8_t >
    {
        constexpr static inline char ctype_v                = 'c';
        constexpr static inline auto serialization_type_v   = "c";
        template< typename T, auto CRC_V >
        constexpr static auto XCoreTextFile(T& FileStream, ::xproperty::any& Any)
        {
            if (Any.m_pType == nullptr || Any.m_pType->m_GUID != guid_v) Any.Reset<std::int8_t>();
            return FileStream.Field(CRC_V, "Value:?", Any.get<std::int8_t>());
        }
    };

    template<>
    struct var_type<std::uint8_t> : var_defaults<"u8", std::uint8_t >
    {
        constexpr static inline char ctype_v                = 'h';
        constexpr static inline auto serialization_type_v   = "h";
        template< typename T, auto CRC_V >
        constexpr static auto XCoreTextFile(T& FileStream, ::xproperty::any& Any)
        {
            if (Any.m_pType == nullptr || Any.m_pType->m_GUID != guid_v) Any.Reset<std::uint8_t>();
            return FileStream.Field(CRC_V, "Value:?", Any.get<std::uint8_t>());
        }
    };

    template<>
    struct var_type<char> : var_type<std::int8_t>
    {
    };

    template<>
    struct var_type<bool> : var_defaults<"bool", bool >
    {
        constexpr static inline char ctype_v                = 'b';
        constexpr static inline auto serialization_type_v   = "c";
        template< typename T, auto CRC_V >
        constexpr static auto XCoreTextFile(T& FileStream, ::xproperty::any& Any)
        {
            if (Any.m_pType == nullptr || Any.m_pType->m_GUID != guid_v) Any.Reset<bool>();
            if constexpr (sizeof(bool) == sizeof(std::int8_t)) return FileStream.Field(CRC_V, "Value:?", reinterpret_cast<std::int8_t&>(Any.get<bool>()));
            else
            {
                std::int8_t x = static_cast<std::int8_t>(Any.get<bool>());
                auto Err = FileStream.Field(CRC_V, "Value:?", x);
                Any.set<bool>(static_cast<bool>(x));
                return Err;
            }
        }
    };

    template<>
    struct var_type<float> : var_defaults<"f32", float >
    {
        constexpr static inline char ctype_v                = 'f';
        constexpr static inline auto serialization_type_v   = "f";
        template< typename T, auto CRC_V >
        constexpr static auto XCoreTextFile(T& FileStream, ::xproperty::any& Any)
        {
            if (Any.m_pType == nullptr || Any.m_pType->m_GUID != guid_v) Any.Reset<float>();
            return FileStream.Field(CRC_V, "Value:?", Any.get<float>());
        }
    };

    template<>
    struct var_type<double> : var_defaults<"f64", double >
    {
        constexpr static inline char ctype_v                = 'F';
        constexpr static inline auto serialization_type_v   = "F";
        template< typename T, auto CRC_V >
        constexpr static auto XCoreTextFile(T& FileStream, ::xproperty::any& Any)
        {
            if (Any.m_pType == nullptr || Any.m_pType->m_GUID != guid_v) Any.Reset<double>();
            return FileStream.Field(CRC_V, "Value:?", Any.get<double>());
        }
    };

    template<>
    struct var_type<std::string> : var_defaults<"string", std::string >
    {
        constexpr static inline char ctype_v                = 's';
        constexpr static inline auto serialization_type_v   = "s";
        template< typename T, auto CRC_V >
        constexpr static auto XCoreTextFile(T& FileStream, ::xproperty::any& Any)
        {
            if (Any.m_pType == nullptr || Any.m_pType->m_GUID != guid_v) Any.Reset<std::string>();
            return FileStream.Field(CRC_V, "Value:?", Any.get<std::string>());
        }
    };

    template<>
    struct var_type<std::wstring> : var_defaults<"wstring", std::wstring >
    {
        constexpr static inline char ctype_v                = 'S';
        constexpr static inline auto serialization_type_v   = "S";
        template< typename T, auto CRC_V >
        constexpr static auto XCoreTextFile(T& FileStream, ::xproperty::any& Any)
        {
            if (Any.m_pType == nullptr || Any.m_pType->m_GUID != guid_v) Any.Reset<std::wstring>();
            return FileStream.Field(CRC_V, "Value:?", Any.get<std::wstring>());
        }
    };

    xresource::instance_guid ResourcePointerToGUID(const xresource::full_guid& FullGuid);

    template<>
    struct var_type<xresource::full_guid> : var_defaults<"full_guid", xresource::full_guid >
    {
        constexpr static inline char ctype_v                = 'X';
        constexpr static inline auto serialization_type_v   = "GG";
        template< typename T, auto CRC_V >
        constexpr static auto XCoreTextFile(T& FileStream, ::xproperty::any& Any)
        {
            if (Any.m_pType == nullptr || Any.m_pType->m_GUID != guid_v) Any.Reset<xresource::full_guid>();
            auto G = Any.get<xresource::full_guid>();

            if (not FileStream.isReading() && G.m_Instance.isPointer())
            {
                G.m_Instance = ResourcePointerToGUID(G);
            }

            assert(FileStream.isReading() || (not FileStream.isReading() && (G.m_Instance.empty() || not G.m_Instance.isPointer())));
            auto Err = FileStream.Field(CRC_V, "Value:?", G.m_Instance.m_Value, G.m_Type.m_Value);

            // a file can only hold real guids (odd: an even value is a pointer in memory) - an even one written by hand used to assert later, on the next save
            if (not Err && FileStream.isReading() && not G.m_Instance.empty() && G.m_Instance.isPointer()) { std::printf("Error: the resource guid #%llX is not valid (a resource guid is odd): read as unassigned\n", (unsigned long long)G.m_Instance.m_Value); G.m_Instance.m_Value = 0; }
            if (not Err && FileStream.isReading()) Any.get<atomic_type>() = G;

            return Err;
        }
    };

    template< xresource::type_guid T_GUID_V >
    struct var_type<xresource::def_guid<T_GUID_V>> : var_defaults<"full_guid", xresource::def_guid<T_GUID_V>>
    {
        using type                                          = xresource::def_guid<T_GUID_V>;
        using atomic_type                                   = xresource::full_guid;
        using specializing_t                                = atomic_type;

        // Share guid_v with full_guid
        inline constexpr static auto guid_v                 = var_type<xresource::full_guid>::guid_v;
        inline constexpr static bool is_pointer_v           = false;
        inline constexpr static auto ctype_v                = var_type<xresource::full_guid>::ctype_v;
        inline constexpr static auto serialization_type_v   = var_type<xresource::full_guid>::serialization_type_v;

        // Help deal with conversions between full_guid and def_guid
        thread_local static atomic_type temp;

        constexpr static specializing_t* getObject(type& MemberVar, context&) noexcept
        {
            temp = MemberVar;
            return &temp;
        }

        constexpr static atomic_type* getAtomic(type& MemberVar, context& C) noexcept
        {
            return getObject(MemberVar, C);
        }

        constexpr static void Write(type& MemberVar, const atomic_type& Data, context&) noexcept
        {
            assert(Data.m_Type == T_GUID_V); // Runtime check
            MemberVar.m_Instance = Data.m_Instance;
        }

        constexpr static void Read(const type& MemberVar, atomic_type& Data, context&) noexcept
        {
            Data.m_Instance = MemberVar.m_Instance;
            Data.m_Type     = T_GUID_V;
        }

        constexpr static void VoidConstruct     (data_memory& Data)                     noexcept { new(&Data) type{}; }
        constexpr static void Destruct          (data_memory& Data)                     noexcept { reinterpret_cast<type&>(Data).~type(); }
        constexpr static void MoveConstruct     (data_memory& Data1, type&& Data2)      noexcept { new(&Data1) type{ std::move(Data2) }; }
        constexpr static void CopyConstruct     (data_memory& Data1, const type& Data2) noexcept { new(&Data1) type{ Data2 }; }

        // Use same serialization as full_guid
        template< typename T, auto CRC_V >
        constexpr static auto XCoreTextFile(T& FileStream, ::xproperty::any& Any)
        {
            if (Any.m_pType == nullptr || Any.m_pType->m_GUID != guid_v) Any.Reset<atomic_type>();
            auto G = Any.get<atomic_type>();

            if (not FileStream.isReading() && G.m_Instance.isPointer()) 
            {
                G.m_Instance = ResourcePointerToGUID(G);
            }

            assert(FileStream.isReading() || (!FileStream.isReading() && (G.m_Instance.empty() || !G.m_Instance.isPointer()) && G.m_Type == T_GUID_V));
            auto Err = FileStream.Field(CRC_V, "Value:?", G.m_Instance.m_Value, G.m_Type.m_Value);

            if (not Err && FileStream.isReading() && not G.m_Instance.empty() && G.m_Instance.isPointer()) { std::printf("Error: the resource guid #%llX is not valid (a resource guid is odd): read as unassigned\n", (unsigned long long)G.m_Instance.m_Value); G.m_Instance.m_Value = 0; }
            if (not Err && FileStream.isReading())
            {
                if(G.m_Type == T_GUID_V) 
                {
                    Any.get<atomic_type>() = G;
                }
                else
                {
                    printf("There is a resource type missmatch!\n");
                    assert(false);
                }
            }

            return Err;
        }
    };
}

//
// USEFULL GROUPS 
// 
namespace xproperty::settings
{
    using vector3_group = obj_group<"Vector3">;
    using vector2_group = obj_group<"Vector2">;
    using vector4_group = obj_group<"Vector4">;     // four floats on one row, like vector3_group
    using color3_group  = obj_group<"Color3">;      // R, G, B on one row and a box of the color that opens a picker: float members as stored, uint8 members 0..255 (sRGB)
    using color4_group  = obj_group<"Color4">;      // the same with A
    // A struct whose first member is a name (a string: the row's label is its last "/" section) and whose second is the value (any type, a union view included):
    // drawn as one row, the label and the value's own widget (xproperty::sprop::container::prop is the standard one; any struct can use it)
    using sprop_union_group = obj_group<"SpropUnion">;
}

//
// SUPPORTING C-POINTERS TYPES
// 
namespace xproperty::settings
{
    template<typename T>
    requires(std::is_function_v<T> == false)
    struct var_type<T*> : var_ref_defaults<"pointer", T*> {};

    template<typename T>
    requires(std::is_function_v<T> == false)
    struct var_type<T**> : var_ref_defaults<"ppointer", T**> {};
}

//
// SUPPORTING CPP POINTERS TYPES
//
namespace xproperty::settings
{
    template< typename T>
    requires(std::is_function_v<T> == false)
    struct var_type<std::unique_ptr<T>> : var_ref_defaults<"unique_ptr", std::unique_ptr<T>> {};

    template< typename T>
    requires(std::is_function_v<T> == false)
    struct var_type<std::shared_ptr<T>> : var_ref_defaults<"shared_ptr", std::shared_ptr<T>> {};
}

//
// SUPPORTING CPP LISTS TYPES
//
namespace xproperty::settings
{
    template< typename T >
    struct var_type<std::span<T>> : var_list_defaults< "span", std::span<T>, T > {};

    template< typename T, auto N >
    struct var_type<std::array<T, N>> : var_list_defaults< "array", std::array<T, N>, T> {};

    namespace details
    {
        template <typename...> struct is_std_unique_ptr final : std::false_type {};
        template<class T, typename... Args>
        struct is_std_unique_ptr<std::unique_ptr<T, Args...>> final : std::true_type {};
    }

    template< typename T >
    struct var_type<std::vector<T>> : var_list_defaults< "vector", std::vector<T>, T>
    {
        using type = typename var_list_defaults< "vector", std::vector<T>, T>::type;
        inline constexpr static bool has_real_setSize_v = true;
        constexpr static void setSize(type& MemberVar, const std::size_t Size, context&) noexcept
        {
            MemberVar.resize(Size);

            // If it is a vector of a unique pointers we can initialize them right away...
            // Otherwise, when we try to access the nullptr pointer, and it will blow up... 
            if constexpr (details::is_std_unique_ptr<T>::value)
            {
                for (auto& E : MemberVar)
                    E = std::make_unique<typename T::element_type>();
            }
        }
    };
}

//
// A LIST ADDRESSED BY KEYS (a "hash map that lies"): a std::vector in the order it was made, each element found by a key it carries
// (T_KEY_MEMBER_V), so a path names an element by what it is ("Params[G:7257830919075590942]/X"), not by where it is: a list whose order
// changes (a material's parameters) or whose elements come and go (sparse overrides) keeps every recorded path pointing at the same element.
// The key is the owner's choice: a stable id where there is one, a hash of the name where there is not.
// Saving walks it in order. Finding (a load, a set by path) tries the hint first - the last one found, then the one after it: a load sets
// each element's properties one after another and goes in order, so that is O(1) - and searches linearly only when it misses. A key not
// there is appended (as std::map's var_type does).
//
namespace xproperty
{
    template< typename T, auto T_KEY_MEMBER_V >
    struct keyed_vector : std::vector<T>
    {
        using key_t = std::remove_cvref_t<decltype(std::declval<T&>().*T_KEY_MEMBER_V)>;

        using std::vector<T>::vector;                                                       // (a vector's constructors: a list, a count, ...)
        keyed_vector() = default;
        keyed_vector( std::vector<T> V ) noexcept : std::vector<T>(std::move(V)) {}
        keyed_vector& operator = ( std::vector<T> V ) noexcept { std::vector<T>::operator=(std::move(V)); m_Hint = 0; return *this; }

        T* find( const key_t& Key ) noexcept
        {
            const std::size_t n = this->size();
            for( std::size_t i = m_Hint; i < n && i <= m_Hint + 1; ++i )
                if( (*this)[i].*T_KEY_MEMBER_V == Key ) { m_Hint = i; return &(*this)[i]; }
            for( std::size_t i = 0; i < n; ++i )
                if( (*this)[i].*T_KEY_MEMBER_V == Key ) { m_Hint = i; ++m_nSearches; return &(*this)[i]; }
            // the last one added keeps answering to the key it was added by, until the next is added: an element whose key member one of
            // its own properties writes (a file of the old form, by place: "List[G:0]/ID = 77", then "List[G:0]/V") stays one element
            if( m_bAdded && m_AddedKey == Key && m_AddedAt < n ) { m_Hint = m_AddedAt; return &(*this)[m_AddedAt]; }
            return nullptr;
        }
        const T* find( const key_t& Key ) const noexcept { return const_cast<keyed_vector*>(this)->find(Key); }

        T& findOrAdd( const key_t& Key ) noexcept
        {
            if( auto* p = find(Key) ) return *p;
            auto& E = this->emplace_back();
            E.*T_KEY_MEMBER_V = Key;
            m_Hint     = this->size() - 1;
            m_bAdded   = true;
            m_AddedKey = Key;
            m_AddedAt  = m_Hint;
            if( m_pOnAdd ) m_pOnAdd(E, m_pOnAddUser);
            return E;
        }

        std::size_t m_Hint      = 0;            // the last one found: where the next find looks first (it, then the one after it)
        std::size_t m_nSearches = 0;            // finds that missed the hint (measurement)
        bool        m_bAdded    = false;        // the last one findOrAdd added, and the key it was added by
        key_t       m_AddedKey  = {};
        std::size_t m_AddedAt   = 0;
        void      (*m_pOnAdd)(T&, void*) = nullptr;     // the owner's: an element a path adds (its key set) made ready - what it needs that the key does not say
        void*       m_pOnAddUser         = nullptr;
    };
}

namespace xproperty::settings
{
    template< typename T, auto T_KEY_MEMBER_V >
    struct var_type<xproperty::keyed_vector<T, T_KEY_MEMBER_V>>
        : var_list_defaults< "kvector", xproperty::keyed_vector<T, T_KEY_MEMBER_V>, T, typename std::vector<T>::iterator, typename xproperty::keyed_vector<T, T_KEY_MEMBER_V>::key_t >
    {
        using base              = var_list_defaults< "kvector", xproperty::keyed_vector<T, T_KEY_MEMBER_V>, T, typename std::vector<T>::iterator, typename xproperty::keyed_vector<T, T_KEY_MEMBER_V>::key_t >;
        using type              = typename base::type;
        using specializing_t    = typename base::specializing_t;
        using begin_iterator    = typename base::begin_iterator;
        using atomic_key        = typename base::atomic_key;

        constexpr static void            IteratorToKey(const type&, any& Key, const begin_iterator& I, context&) noexcept { Key.set<atomic_key>((*I).*T_KEY_MEMBER_V); }
        constexpr static specializing_t* getObject(type& MemberVar, const any& Key, context&) noexcept { return &MemberVar.findOrAdd(Key.get<atomic_key>()); }
    };
}

//
// SUPPORTING C LISTS TYPES
//
namespace xproperty::settings
{
    template< typename T, std::size_t N >
    struct var_type<T[N]> : var_list_native_defaults< "C-Array1D", N, T[N], T, std::size_t > {};

    template< typename T, std::size_t N1, std::size_t N2 >
    struct var_type<T[N1][N2]> : var_list_native_defaults< "C-Array2D", N1, T[N1][N2], T[N2], std::size_t > {};

    template< typename T, std::size_t N1, std::size_t N2, std::size_t N3>
    struct var_type<T[N1][N2][N3]> : var_list_native_defaults< "C-Array3D", N1, T[N1][N2][N3], T[N2][N3], std::size_t > {};
}

//
// SUPPORTING ADVANCED CPP LISTS TYPES
//
namespace xproperty::settings
{
    template< typename T_KEY, typename T_VALUE_TYPE >
    struct var_type<std::map<T_KEY, T_VALUE_TYPE>> : var_list_defaults< "map", std::map<T_KEY, T_VALUE_TYPE>, T_VALUE_TYPE, typename std::map<T_KEY, T_VALUE_TYPE>::iterator, T_KEY >
    {
        using base              = var_list_defaults< "map", std::map<T_KEY, T_VALUE_TYPE>, T_VALUE_TYPE, typename std::map<T_KEY, T_VALUE_TYPE>::iterator, T_KEY >;
        using type              = typename base::type;
        using specializing_t    = typename base::specializing_t;
        using begin_iterator    = typename base::begin_iterator;
        using atomic_key        = typename base::atomic_key;

        constexpr static void             IteratorToKey(const type& MemberVar, any& Key, const begin_iterator& I, context&) noexcept { Key.set<atomic_key>(I->first); }
        constexpr static specializing_t* getObject(type& MemberVar, const any& Key, context&) noexcept
        {
            auto p = MemberVar.find(Key.get<atomic_key>());

            // if we don't find it then we are going to add it!
            if (p == MemberVar.end())
            {
                MemberVar[Key.get<atomic_key>()] = T_VALUE_TYPE{};
                p = MemberVar.find(Key.get<atomic_key>());
            }

            return &p->second;
        }
        constexpr static specializing_t* IteratorToObject(type& MemberVar, begin_iterator& I, context&) noexcept { return &(*I).second; }
    };

    template< typename T_KEY, typename T_VALUE_TYPE >
    struct var_type<std::unordered_map<T_KEY, T_VALUE_TYPE>> : var_list_defaults< "umap", std::unordered_map<T_KEY, T_VALUE_TYPE>, T_VALUE_TYPE, typename std::unordered_map<T_KEY, T_VALUE_TYPE>::iterator, T_KEY >
    {
        using base              = var_list_defaults< "umap", std::unordered_map<T_KEY, T_VALUE_TYPE>, T_VALUE_TYPE, typename std::unordered_map<T_KEY, T_VALUE_TYPE>::iterator, T_KEY >;
        using type              = typename base::type;
        using specializing_t    = typename base::specializing_t;
        using begin_iterator    = typename base::begin_iterator;
        using atomic_key        = typename base::atomic_key;

        constexpr static void            IteratorToKey(const type& MemberVar, any& Key, const begin_iterator& I, context&) noexcept { Key.set<atomic_key>(I->first); }
        constexpr static specializing_t* getObject(type& MemberVar, const any& Key, context&) noexcept
        {
            auto p = MemberVar.find(Key.get<atomic_key>());

            // if we don't find it then we are going to add it!
            if (p == MemberVar.end())
            {
                MemberVar[Key.get<atomic_key>()] = T_VALUE_TYPE{};
                p = MemberVar.find(Key.get<atomic_key>());
            }

            return &p->second;
        }
        constexpr static specializing_t* IteratorToObject(type& MemberVar, begin_iterator& I, context&) noexcept { return &(*I).second; }
    };
}

// ------------------------------------------------------------------------------
// CUSTOM USER DATA PER PROPERTY
// ------------------------------------------------------------------------------
namespace xproperty::settings
{
    struct member_help_t : ::xproperty::member_user_data<"help">
    {
        const char* m_pHelp;
    };
}

// We put what the user interface in a different namespace
// to make it less verbose for the user.
namespace xproperty
{
    template< xproperty::details::fixed_string HELP >
    struct member_help : settings::member_help_t
    {
        constexpr  member_help() noexcept
            : member_help_t{ .m_pHelp = HELP.m_Value } {
        }
    };
}

// ------------------------------------------------------------------------------
// GROUPING ALL THE ATOMIC TYPES AS A TUPLE
// ------------------------------------------------------------------------------
namespace xproperty::settings
{
    using atomic_types_tuple = std::tuple
    < std::int32_t
    , std::uint32_t
    , std::int16_t
    , std::uint16_t
    , std::int8_t
    , std::uint8_t
    , float
    , double
    , std::string
    , std::wstring
    , std::uint64_t
    , std::int64_t
    , bool
    , xresource::full_guid
    >;
}

// ------------------------------------------------------------------------------
// USEFUL FUNCTIONS
// ------------------------------------------------------------------------------
namespace xproperty::settings
{
    inline std::string wstring_to_utf8(std::wstring_view Wide);       // defined below, with its other half

    inline int AnyToString(std::span<char> String, const xproperty::any& Value) noexcept
    {
        switch (Value.getTypeGuid())
        {
        case ::xproperty::settings::var_type<std::int32_t>::guid_v:           return sprintf_s(String.data(), String.size(), "%d",    Value.get<std::int32_t>());
        case ::xproperty::settings::var_type<std::uint32_t>::guid_v:          return sprintf_s(String.data(), String.size(), "%u",    Value.get<std::uint32_t>());
        case ::xproperty::settings::var_type<std::int16_t>::guid_v:           return sprintf_s(String.data(), String.size(), "%d",    Value.get<std::int16_t>());
        case ::xproperty::settings::var_type<std::uint16_t>::guid_v:          return sprintf_s(String.data(), String.size(), "%u",    Value.get<std::uint16_t>());
        case ::xproperty::settings::var_type<std::int8_t>::guid_v:            return sprintf_s(String.data(), String.size(), "%d",    Value.get<std::int8_t>());
        case ::xproperty::settings::var_type<std::uint8_t>::guid_v:           return sprintf_s(String.data(), String.size(), "%u",    Value.get<std::uint8_t>());
        case ::xproperty::settings::var_type<float>::guid_v:                  return sprintf_s(String.data(), String.size(), "%f",    Value.get<float>());
        case ::xproperty::settings::var_type<double>::guid_v:                 return sprintf_s(String.data(), String.size(), "%f",    Value.get<double>());
        case ::xproperty::settings::var_type<std::string>::guid_v:            return sprintf_s(String.data(), String.size(), "%s",    Value.get<std::string>().c_str());
        case ::xproperty::settings::var_type<std::wstring>::guid_v:           return sprintf_s(String.data(), String.size(), "%s",    wstring_to_utf8(Value.get<std::wstring>()).c_str());
        case ::xproperty::settings::var_type<std::uint64_t>::guid_v:          return sprintf_s(String.data(), String.size(), "%llu",  Value.get<std::uint64_t>());
        case ::xproperty::settings::var_type<std::int64_t>::guid_v:           return sprintf_s(String.data(), String.size(), "%lld",  Value.get<std::int64_t>());
        case ::xproperty::settings::var_type<bool>::guid_v:                   return sprintf_s(String.data(), String.size(), "%s",    Value.get<bool>() ? "true" : "false");
        case ::xproperty::settings::var_type<xresource::full_guid>::guid_v:   return sprintf_s(String.data(), String.size(), "%llX, %llX", Value.get<xresource::full_guid>().m_Instance.m_Value, Value.get<xresource::full_guid>().m_Type.m_Value);
        default: assert(false); break;
        }

        return 0;
    }

    // The text of a property as a person writes it (the Inspector, the command line, a script) is UTF-8; a std::wstring is UTF-16 on Windows (UTF-32 elsewhere): these two convert between them
    // by themselves, not through the locale of the C runtime (in the default "C" locale every byte above 127 became a character of its own: an accented letter was two).
    // A byte sequence that is not valid UTF-8 becomes U+FFFD, one character for each bad byte.
    inline
    std::wstring utf8_to_wstring(std::string_view Utf8)
    {
        std::wstring Out;
        Out.reserve(Utf8.size());
        const auto Push = [&](std::uint32_t Cp)
        {
            if constexpr (sizeof(wchar_t) == 2)
            {
                if (Cp >= 0x10000) { Cp -= 0x10000; Out.push_back(static_cast<wchar_t>(0xD800 + (Cp >> 10))); Out.push_back(static_cast<wchar_t>(0xDC00 + (Cp & 0x3FF))); return; }
            }
            Out.push_back(static_cast<wchar_t>(Cp));
        };
        for (std::size_t i = 0; i < Utf8.size();)
        {
            const auto B = static_cast<unsigned char>(Utf8[i]);
            std::uint32_t Cp = 0xFFFD;
            std::size_t   Length = 1;
            if      (B < 0x80)             { Cp = B; }
            else if ((B & 0xE0) == 0xC0)   { Length = 2; Cp = B & 0x1F; }
            else if ((B & 0xF0) == 0xE0)   { Length = 3; Cp = B & 0x0F; }
            else if ((B & 0xF8) == 0xF0)   { Length = 4; Cp = B & 0x07; }
            if (Length > 1)
            {
                bool bGood = i + Length <= Utf8.size();
                for (std::size_t k = 1; bGood && k < Length; ++k)
                {
                    const auto C = static_cast<unsigned char>(Utf8[i + k]);
                    if ((C & 0xC0) != 0x80) bGood = false; else Cp = (Cp << 6) | (C & 0x3F);
                }
                if (!bGood) { Cp = 0xFFFD; Length = 1; }
            }
            Push(Cp);
            i += Length;
        }
        return Out;
    }

    inline
    std::string wstring_to_utf8(std::wstring_view Wide)
    {
        std::string Out;
        Out.reserve(Wide.size());
        for (std::size_t i = 0; i < Wide.size(); ++i)
        {
            std::uint32_t Cp = static_cast<std::uint32_t>(Wide[i]);
            if constexpr (sizeof(wchar_t) == 2)
            {
                if (Cp >= 0xD800 && Cp <= 0xDBFF && i + 1 < Wide.size())
                {
                    const auto Low = static_cast<std::uint32_t>(Wide[i + 1]);
                    if (Low >= 0xDC00 && Low <= 0xDFFF) { Cp = 0x10000 + ((Cp - 0xD800) << 10) + (Low - 0xDC00); ++i; }
                }
            }
            if      (Cp < 0x80)    { Out.push_back(static_cast<char>(Cp)); }
            else if (Cp < 0x800)   { Out.push_back(static_cast<char>(0xC0 | (Cp >> 6)));  Out.push_back(static_cast<char>(0x80 | (Cp & 0x3F))); }
            else if (Cp < 0x10000) { Out.push_back(static_cast<char>(0xE0 | (Cp >> 12))); Out.push_back(static_cast<char>(0x80 | ((Cp >> 6) & 0x3F))); Out.push_back(static_cast<char>(0x80 | (Cp & 0x3F))); }
            else                   { Out.push_back(static_cast<char>(0xF0 | (Cp >> 18))); Out.push_back(static_cast<char>(0x80 | ((Cp >> 12) & 0x3F))); Out.push_back(static_cast<char>(0x80 | ((Cp >> 6) & 0x3F))); Out.push_back(static_cast<char>(0x80 | (Cp & 0x3F))); }
        }
        return Out;
    }

    inline
    std::wstring convert_span_to_wstring(std::span<char> span) {
        // the text ends at the first zero byte, or at the end of the span (the span may be a buffer with room to spare)
        std::size_t Length = 0;
        while (Length < span.size() && span[Length] != '\0') ++Length;
        return utf8_to_wstring(std::string_view(span.data(), Length));
    }

    inline
    size_t strnlen(const char* str, size_t maxlen)
    {
        size_t len = 0;
        while (len < maxlen && str[len] != '\0') {
            ++len;
        }
        return len;
    }

    inline
    xresource::full_guid convert_span_to_full_guid(std::span<char> input)
    {
        size_t              len = strnlen(input.data(), input.size());
        std::string_view    sv(input.data(), len);

        auto trim = [](std::string_view v) -> std::string_view
        {
            size_t start = v.find_first_not_of(" \t");
            if (start == std::string_view::npos) return {};
            size_t end = v.find_last_not_of(" \t");
            return v.substr(start, end - start + 1);
        };

        size_t comma_pos = sv.find(',');
        std::uint64_t a=0, b=0;
        if (comma_pos == std::string_view::npos)
        {
            std::printf("Warning: Invalid format: missing comma\n");
        }
        else
        {
            std::string_view first  = trim(sv.substr(0, comma_pos));
            std::string_view second = trim(sv.substr(comma_pos + 1));

            auto res1 = std::from_chars(first.data(), first.data() + first.size(), a, 16);
            if (res1.ec != std::errc()) 
            {
                std::printf("Warning: Invalid Instance GUID hex value\n");
            }

            auto res2 = std::from_chars(second.data(), second.data() + second.size(), b, 16);
            if (res2.ec != std::errc()) 
            {
                std::printf("Warning: Invalid Type GUID hex value\n");
            }
        }

        return xresource::full_guid{ {a}, {b} };
    }

    // A value from its text: false (Value untouched) when the text is not one of the type (a number with letters, a full guid without its
    // comma) or the type is not known - a console command's bad value is refused, not set (std::stol threw through noexcept: abort, C26 2026-11-09)
    inline bool StringToAny( xproperty::any& Value, std::uint32_t TypeGUID, const std::span<char> String) noexcept
    {
        const std::string_view S = [&] { std::string_view v(String.data(), strnlen(String.data(), String.size())); const auto b = v.find_first_not_of(" \t"); if (b == std::string_view::npos) return std::string_view{}; return v.substr(b, v.find_last_not_of(" \t") - b + 1); }();
        const auto Int = [&]<class T>(T& Out) -> bool { if (S.empty()) return false; const char* p = S.data(); if (*p == '+') ++p; const auto R = std::from_chars(p, S.data() + S.size(), Out); return R.ec == std::errc{} && R.ptr == S.data() + S.size(); };
        const auto Real = [&](double& Out) -> bool { if (S.empty()) return false; std::string Z(S); char* pEnd = nullptr; Out = std::strtod(Z.c_str(), &pEnd); return pEnd == Z.c_str() + Z.size(); };
        switch (TypeGUID)
        {
        case ::xproperty::settings::var_type<std::int32_t>::guid_v:   { std::int32_t  v; if (!Int(v)) return false; Value.set<std::int32_t>(v);  return true; }
        case ::xproperty::settings::var_type<std::uint32_t>::guid_v:  { std::uint32_t v; if (!Int(v)) return false; Value.set<std::uint32_t>(v); return true; }
        case ::xproperty::settings::var_type<std::int16_t>::guid_v:   { std::int16_t  v; if (!Int(v)) return false; Value.set<std::int16_t>(v);  return true; }
        case ::xproperty::settings::var_type<std::uint16_t>::guid_v:  { std::uint16_t v; if (!Int(v)) return false; Value.set<std::uint16_t>(v); return true; }
        case ::xproperty::settings::var_type<std::int8_t>::guid_v:    { int v; if (!Int(v) || v < -128 || v > 127) return false; Value.set<std::int8_t>(static_cast<std::int8_t>(v)); return true; }
        case ::xproperty::settings::var_type<std::uint8_t>::guid_v:   { int v; if (!Int(v) || v < 0 || v > 255) return false; Value.set<std::uint8_t>(static_cast<std::uint8_t>(v)); return true; }
        case ::xproperty::settings::var_type<float>::guid_v:          { double v; if (!Real(v)) return false; Value.set<float>(static_cast<float>(v)); return true; }
        case ::xproperty::settings::var_type<double>::guid_v:         { double v; if (!Real(v)) return false; Value.set<double>(static_cast<float>(v)); return true; }      // (as before: through a float)
        case ::xproperty::settings::var_type<std::string>::guid_v:    Value.set<std::string>(std::string(String.data(), String.size()));   return true;
        case ::xproperty::settings::var_type<std::wstring>::guid_v:   Value.set<std::wstring>(convert_span_to_wstring(String));             return true;
        case ::xproperty::settings::var_type<std::uint64_t>::guid_v:  { std::uint64_t v; if (!Int(v)) return false; Value.set<std::uint64_t>(v); return true; }
        case ::xproperty::settings::var_type<std::int64_t>::guid_v:   { std::int64_t  v; if (!Int(v)) return false; Value.set<std::int64_t>(v);  return true; }
        case ::xproperty::settings::var_type<bool>::guid_v:           Value.set<bool>((String[0]=='t' || String[0]=='1' || String[0]=='T')?true:false);  return true;
        case ::xproperty::settings::var_type<xresource::full_guid>::guid_v:
        {
            const auto c = S.find(',');
            if (c == std::string_view::npos) return false;
            const auto Hex = [](std::string_view v) { const auto b = v.find_first_not_of(" \t"); if (b == std::string_view::npos) return false; v = v.substr(b, v.find_last_not_of(" \t") - b + 1); std::uint64_t x; const auto R = std::from_chars(v.data(), v.data() + v.size(), x, 16); return R.ec == std::errc{} && R.ptr == v.data() + v.size(); };
            if (!Hex(S.substr(0, c)) || !Hex(S.substr(c + 1))) return false;
            const auto G = convert_span_to_full_guid(String);
            // a resource guid is odd: an even value is a pointer in memory, and a reference set to one made the render read through it (a Mesh/Geom
            // set to an even guid from the console killed the editor in RenderScene) - refused, as a file's even guid is read as unassigned
            if (!G.m_Instance.empty() && G.m_Instance.isPointer()) { std::printf("Error: the resource guid #%llX is not valid (a resource guid is odd): refused\n", (unsigned long long)G.m_Instance.m_Value); return false; }
            Value.set<xresource::full_guid>(G);
            return true;
        }
        default: break;     // (a type this does not read: refused)
        }
        return false;
    }

    //
    // Example convert from ctype to guid (Thanks to the atomic_types_tuple)
    //
    namespace details
    {
        // Collisionless hash map creation
        static constexpr auto ctype_to_guid_hashtable_v = []<typename...T>(std::tuple<T...>*) consteval
        {
            std::array<std::uint32_t, 256> CType2GUID{};
            ((CType2GUID[xproperty::settings::var_type<T>::ctype_v] = xproperty::settings::var_type<T>::guid_v), ...);

            return CType2GUID;

        }(static_cast<atomic_types_tuple*>(0));

        struct entry
        {
            std::uint32_t m_GUID{};
            char          m_CType{};
        };

        // Collision based hash map creation
        static constexpr auto guid_to_ctype_hash_size_v = 256;
        static constexpr auto guid_to_ctype_hashtable_v = []<typename...T>(std::tuple<T...>*) consteval
        {
            std::array<entry, guid_to_ctype_hash_size_v> GUID2XTypeHash{};

            // Fill the hash
            ([&]<typename X>(X*)
            {
                auto Index = xproperty::settings::var_type<X>::guid_v % guid_to_ctype_hash_size_v;
                for (; GUID2XTypeHash[Index].m_CType; ) Index = (Index + 1) % guid_to_ctype_hash_size_v;
                GUID2XTypeHash[Index].m_GUID = xproperty::settings::var_type<X>::guid_v;
                GUID2XTypeHash[Index].m_CType = xproperty::settings::var_type<X>::ctype_v;
            }(static_cast<T*>(0)), ...);

            return GUID2XTypeHash;

        }(static_cast<atomic_types_tuple*>(0));
    }
    
    constexpr std::uint32_t CTypeToGUID(const char Type) noexcept
    {
        // Convert to GUID
        auto E = details::ctype_to_guid_hashtable_v[Type];
        assert(E != 0);
        return E;
    }
    

    constexpr char GUIDToCType(std::uint32_t GUID) noexcept
    {
        // Hash map look up
        auto Index = GUID % details::guid_to_ctype_hash_size_v;
        do
        {
            auto& E = details::guid_to_ctype_hashtable_v[Index];
            assert(E.m_GUID);
            if (E.m_GUID == GUID) break;
            Index = (Index + 1) % details::guid_to_ctype_hash_size_v;
        } while (true);

        return details::guid_to_ctype_hashtable_v[Index].m_CType;
    }
}

// ------------------------------------------------------------------------------
//  ADD SUPPORT FOR IMGUI UI/EDITOR
// ------------------------------------------------------------------------------
#include "dependencies/xproperty/source/examples/imgui/my_property_ui.h"

// ------------------------------------------------------------------------------
//  THIRD-PARTY TYPE BRIDGES
// ------------------------------------------------------------------------------
// These give xresource/xmath types their reflection via a sibling wrapper struct
// (xproperty::settings::reflected_type<T> links the plain type to it) - included here, once, after
// my_property_ui.h (member_flags/member_ui/drag_bar all live there) so every descriptor sees the same,
// fully-set-up registration regardless of its own include order, instead of relying on picking up a
// transitively-included copy at an arbitrary point.
#include "dependencies/xresource_guid/source/bridges/xresource_xproperty_bridge.h"
#include "dependencies/xmath/source/bridge/xmath_to_xproperty.h"

namespace xprop_ui
{
    template<xproperty::details::fixed_string T_HELP_V>
    using help = xproperty::member_help<T_HELP_V>;
}

/////////////////////////////////////////////////////////////////
// DONE
/////////////////////////////////////////////////////////////////
#endif