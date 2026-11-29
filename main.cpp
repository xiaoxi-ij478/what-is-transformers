#define _FRENZY_IS_BLUE

#ifdef _RUMBLE_IS_BLUE
#ifdef _FRENZY_IS_BLUE
#error define only rumble or frenzy
#endif // _FRENZY_IS_BLUE
#endif // _RUMBLE_IS_BLUE

#ifndef _RUMBLE_IS_BLUE
#ifndef _FRENZY_IS_BLUE
#error please define rumble or frenzy
#endif // _FRENZY_IS_BLUE
#endif // _RUMBLE_IS_BLUE

enum class Color {
    Undef,
    Red,
    Blue,
    Green,
    Purple,
    White
};

namespace Transformers
{
    namespace Artstyle
    {
        namespace G1
        {
        }

        namespace G2
        {
        }
    }

    struct Transformers {
        virtual ~Transformers() = default;

        virtual void transform([[maybe_unused]] unsigned type = 0) {}
    };

    struct Autobots : virtual Transformers {};

    struct Decepticons : virtual Transformers {};

    struct Plane : virtual Transformers {};

    struct TripleChanger : virtual Transformers {};

    struct OptimusPrime : virtual Autobots {};

    struct Megatron : virtual Decepticons {};

    struct Soundwave : virtual Decepticons {
        template<Color c>
        struct Casettes : virtual Decepticons {
            constexpr static Color color = c;
        };

        struct Rumble : virtual Casettes <
#ifdef _RUMBLE_IS_BLUE
            Color::Blue
#else
            Color::Red
#endif
            > {};

        struct Frenzy : virtual Casettes <
#ifdef _FRENZY_IS_BLUE
            Color::Blue
#else
            Color::Red
#endif
            > {};
    };

    template<Color c>
    struct Seeker : virtual Plane, virtual Decepticons {};

    template<Color c = Color::Red>
    struct Starscream : virtual Seeker<c> {};

    template<Color c = Color::Blue>
    struct Thundercracker : virtual Seeker<c> {};

    template<Color c = Color::Purple>
    struct Skywrap : virtual Seeker<c> {};

    struct JetFire : virtual Plane, virtual Autobots {};

    struct Blitzwing : virtual TripleChanger, virtual Decepticons {};
}
