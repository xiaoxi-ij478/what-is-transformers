#include <tuple>

#define _FRENZY_IS_BLUE

#if defined _RUMBLE_IS_BLUE && defined _FRENZY_IS_BLUE
#error define only rumble or frenzy
#endif

#if !(defined _RUMBLE_IS_BLUE || defined _FRENZY_IS_BLUE)
#error please define rumble or frenzy
#endif

enum class Color {
    Undef,
    Red,
    Blue,
    Green,
    Purple,
    White,
    Black,
    Yellow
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

    inline namespace __BaseTypes
    {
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

        template<unsigned index, typename Member, typename... OtherMembers>
        struct __get_combiner_member_type_helper {
            // *INDENT-OFF*
            using type =
                typename __get_combiner_member_type_helper<index - 1, OtherMembers...>::type;
            // *INDENT-ON*
        };

        template<typename Member, typename... OtherMembers>
        struct __get_combiner_member_type_helper<0, Member, OtherMembers...> {
            using type = Member;
        };

        template<typename CombinerType, unsigned index>
        struct combiner_member_type;

        template<unsigned index, typename... CombinerMemberTypes>
        struct combiner_member_type<Combiner<CombinerMemberTypes...>, index> {
            static_assert(
                index < sizeof...(CombinerMemberTypes),
                "index must be smaller than member count"
            );

            using type =
                typename __get_combiner_member_type_helper<index, CombinerMemberTypes...>::type;
        };

        template<typename CombinerType, unsigned index>
        using combiner_member_type_t = typename combiner_member_type<CombinerType, index>::type;

        struct TripleChanger : virtual MultiChanger {};

        struct Constructicons : virtual Decepticons {};

        struct Insecticons : virtual Decepticons {};

        template<Color c>
        struct Seeker : virtual Decepticons {};

        struct Dinobots : virtual Autobots {};
    }

    // NVIDIA® Inside
    inline namespace __NVIDIAInside
    {
        struct OptimusPrime : virtual Autobots {};

        struct Bumblebee : virtual Autobots {};

        struct Ironhide : virtual Autobots {};
    }

    inline namespace __Autobots
    {
        struct JetFire : virtual Autobots {};

        struct Jazz : virtual Autobots {};

        struct Sideswipe : virtual Autobots {};

        struct Wheeljack : virtual Autobots {};

        struct Prowl : virtual Autobots {};

        struct Mirage : virtual Autobots {};

        struct Ratcher : virtual Autobots {};

        struct Smokescreen : virtual Autobots {};

        struct Bluestreak : virtual Autobots {};

        struct Hoist : virtual Autobots {};

        struct Hound : virtual Autobots {};

        struct Cliffjumper : virtual Autobots {};

        struct Gears : virtual Autobots {};

        struct Powerglide : virtual Autobots {};

        struct Perceptor : virtual Autobots {};

        inline namespace __Dinobots
        {
            struct Grimlock : virtual Dinobots {};

            struct Sludge : virtual Dinobots {};

            struct Snarl : virtual Dinobots {};

            struct Slag : virtual Dinobots {};

            struct Swoop : virtual Dinobots {};
        }
    }

    inline namespace __Decepticons
    {
        struct Megatron : virtual Decepticons {};

        struct Soundwave : virtual Decepticons {
            // because Blaster also has cassettes, we define Soundwave's
            // cassettes inside his own class
            template<Color c>
            struct Cassettes : virtual Decepticons {
                constexpr static Color color = c;
            };

            // *INDENT-OFF*
            struct Rumble : virtual Cassettes<
#ifdef _RUMBLE_IS_BLUE
                Color::Blue
#else
                Color::Red
#endif
            > {};

            struct Frenzy : virtual Cassettes<
#ifdef _FRENZY_IS_BLUE
                Color::Blue
#else
                Color::Red
#endif
            > {};
            // *INDENT-ON*

            struct Ravage : virtual Cassettes<Color::Black> {};

            struct Laserbeak : virtual Cassettes<Color::Red> {};

            struct Buzzsaw : virtual Cassettes<Color::Yellow> {};

            struct Ratbat : virtual Cassettes<Color::Purple> {};
        };

        struct Shockwave : virtual Decepticons {};

        inline namespace __Seekers
        {
            template<Color c = Color::Red>
            struct Starscream : virtual Seeker<c> {};

            template<Color c = Color::Blue>
            struct Thundercracker : virtual Seeker<c> {};

            template<Color c = Color::Purple>
            struct Skywrap : virtual Seeker<c> {};
        }

        inline namespace __TripleChanger
        {
            struct Blitzwing : virtual TripleChanger, virtual Decepticons {};

            struct Astrotrain : virtual TripleChanger, virtual Decepticons {};
        }

        inline namespace __Constructicons
        {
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
        }

        inline namespace __Insecticons
        {
            struct Shrapnel : virtual Insecticons {};

            struct Bombshell : virtual Insecticons {};

            struct Kickback : virtual Insecticons {};
        }
    }
}
