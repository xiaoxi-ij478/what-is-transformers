#include <tuple>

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

        virtual void transform() = 0;
    };

    struct Autobots : virtual Transformers {};

    struct Decepticons : virtual Transformers {};

    struct MultiChanger : virtual Transformers {
        using Transformers::transform;

        virtual void transform(unsigned type) = 0;
    };

    template<typename... Members>
    struct Combiners : virtual Transformers {
        std::tuple<Members&...> members;
    };

    struct TripleChanger : virtual MultiChanger {};

    struct Constructicons : virtual Decepticons {};

    struct Insecticons : virtual Decepticons {};

    template<Color c>
    struct Seeker : virtual Decepticons {};

    struct Dinobots : virtual Autobots {};

    struct OptimusPrime : virtual Autobots {};

    struct Bumblebee : virtual Autobots {};

    struct Megatron : virtual Decepticons {};

    struct Soundwave : virtual Decepticons {
        template<Color c>
        struct Casettes : virtual Decepticons {
            constexpr static Color color = c;
        };

        // *INDENT-OFF*
        struct Rumble : virtual Casettes<
#ifdef _RUMBLE_IS_BLUE
            Color::Blue
#else
            Color::Red
#endif
        > {};

        struct Frenzy : virtual Casettes<
#ifdef _FRENZY_IS_BLUE
            Color::Blue
#else
            Color::Red
#endif
        > {};
        // *INDENT-ON*
    };

    struct Shockwave : virtual Decepticons {};

    struct JetFire : virtual Autobots {};

    template<Color c = Color::Red>
    struct Starscream : virtual Seeker<c> {};

    template<Color c = Color::Blue>
    struct Thundercracker : virtual Seeker<c> {};

    template<Color c = Color::Purple>
    struct Skywrap : virtual Seeker<c> {};

    struct Blitzwing : virtual TripleChanger, virtual Decepticons {};

    struct Astrotrain : virtual TripleChanger, virtual Decepticons {};

    struct Scrapper : virtual Constructicons {};

    struct Bonecrusher : virtual Constructicons {};

    struct Scavenger : virtual Constructicons {};

    struct Mixmaster : virtual Constructicons {};

    struct Hook : virtual Constructicons {};

    struct LongHaul : virtual Constructicons {};

    // *INDENT-OFF*
    struct Devastator : virtual Combiners<
        Scrapper,
        Bonecrusher,
        Scavenger,
        Mixmaster,
        Hook,
        LongHaul
    >, virtual Decepticons {};
    // *INDENT-ON*

    struct Shrapnel : virtual Insecticons {};

    struct Bombshell : virtual Insecticons {};

    struct Kickback : virtual Insecticons {};

    struct Jazz : virtual Autobots {};

    struct Sideswipe : virtual Autobots {};

    struct Wheeljack : virtual Autobots {};

    struct Grimlock : virtual Dinobots {};

    struct Prowl : virtual Autobots {};
}
