#include <tuple>
#include <string>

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

        struct TripleChanger : virtual MultiChanger {};

        template<typename... Members>
        struct Combiners : virtual Transformers {
            std::tuple<Members&...> members;
        };

        struct Constructicons : virtual Decepticons {};

        struct Insecticons : virtual Decepticons {};

        template<Color c>
        struct Seeker : virtual Decepticons {};

        struct Dinobots : virtual Autobots {};
    }

    // NVIDIA® Inside
    inline namespace __NVIDIAInside
    {
        struct OptimusPrime : virtual Autobots {
            const inline static std::string zh_name = "擎天柱";
        };

        struct Bumblebee : virtual Autobots {
            const inline static std::string zh_name = "大黄蜂";
        };

        struct Ironhide : virtual Autobots {
            const inline static std::string zh_name = "铁皮";
        };
    }

    inline namespace __Autobots
    {
        struct Jetfire : virtual Autobots {
            const inline static std::string zh_name = "天火";
        };

        struct Jazz : virtual Autobots {
            const inline static std::string zh_name = "爵士";
        };

        struct Sideswipe : virtual Autobots {
            const inline static std::string zh_name = "横炮";
        };

        struct Wheeljack : virtual Autobots {
            const inline static std::string zh_name = "千斤顶";
        };

        struct Prowl : virtual Autobots {
            const inline static std::string zh_name = "警车";
        };

        struct RedAlert : virtual Autobots {
            const inline static std::string zh_name = "红色警报";
        };

        struct Mirage : virtual Autobots {
            const inline static std::string zh_name = "幻影";
        };

        struct Ratcher : virtual Autobots {
            const inline static std::string zh_name = "救护车";
        };

        struct Smokescreen : virtual Autobots {
            const inline static std::string zh_name = "烟幕";
        };

        struct Bluestreak : virtual Autobots {
            const inline static std::string zh_name = "蓝霹雳";
        };

        struct Hoist : virtual Autobots {
            const inline static std::string zh_name = "吊车";
        };

        struct Hound : virtual Autobots {
            const inline static std::string zh_name = "探长";
        };

        struct Cliffjumper : virtual Autobots {
            const inline static std::string zh_name = "飞过山";
        };

        struct Gears : virtual Autobots {
            const inline static std::string zh_name = "变速箱";
        };

        struct Powerglide : virtual Autobots {
            const inline static std::string zh_name = "滑翔机";
        };

        struct Perceptor : virtual Autobots {
            const inline static std::string zh_name = "感知器";
        };

        inline namespace __Dinobots
        {
            struct Grimlock : virtual Dinobots {
                const inline static std::string zh_name = "钢锁";
            };

            struct Sludge : virtual Dinobots {
                const inline static std::string zh_name = "淤泥";
            };

            struct Snarl : virtual Dinobots {
                const inline static std::string zh_name = "嚎叫";
            };

            struct Slag : virtual Dinobots {
                const inline static std::string zh_name = "铁渣";
            };

            struct Swoop : virtual Dinobots {
                const inline static std::string zh_name = "飞标";
            };
        }
    }

    inline namespace __Decepticons
    {
        struct Megatron : virtual Decepticons {
            const inline static std::string zh_name = "威震天";
        };

        struct Soundwave : virtual Decepticons {
            const inline static std::string zh_name = "声波";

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
            > {
                const inline static std::string zh_name = "轰隆隆";
            };

            struct Frenzy : virtual Cassettes<
#ifdef _FRENZY_IS_BLUE
                Color::Blue
#else
                Color::Red
#endif
            > {
                const inline static std::string zh_name = "迷乱";
            };
            // *INDENT-ON*

            struct Ravage : virtual Cassettes<Color::Black> {
                const inline static std::string zh_name = "机器狗";
            };

            struct Laserbeak : virtual Cassettes<Color::Red> {
                const inline static std::string zh_name = "激光鸟";
            };

            struct Buzzsaw : virtual Cassettes<Color::Yellow> {
                const inline static std::string zh_name = "圆锯鸟";
            };

            struct Ratbat : virtual Cassettes<Color::Purple> {
                const inline static std::string zh_name = "机器蝙蝠";
            };
        };

        struct Shockwave : virtual Decepticons {
            const inline static std::string zh_name = "震荡波";
        };

        inline namespace __Seekers
        {
            template<Color c = Color::Red>
            struct Starscream : virtual Seeker<c> {
                const inline static std::string zh_name = "红蜘蛛";
            };

            template<Color c = Color::Blue>
            struct Thundercracker : virtual Seeker<c> {
                const inline static std::string zh_name = "惊天雷";
            };

            template<Color c = Color::Purple>
            struct Skywrap : virtual Seeker<c> {
                const inline static std::string zh_name = "闹翻天";
            };
        }

        inline namespace __TripleChanger
        {
            struct Blitzwing : virtual TripleChanger, virtual Decepticons {
                const inline static std::string zh_name = "闪电";
            };

            struct Astrotrain : virtual TripleChanger, virtual Decepticons {
                const inline static std::string zh_name = "大火车";
            };
        }

        inline namespace __Constructicons
        {
            struct Scrapper : virtual Constructicons {
                const inline static std::string zh_name = "铲土机";
            };

            struct Bonecrusher : virtual Constructicons {
                const inline static std::string zh_name = "碾压机";
            };

            struct Scavenger : virtual Constructicons {
                const inline static std::string zh_name = "清扫机";
            };

            struct Mixmaster : virtual Constructicons {
                const inline static std::string zh_name = "搅拌机";
            };

            struct Hook : virtual Constructicons {
                const inline static std::string zh_name = "吊钩";
            };

            struct LongHaul : virtual Constructicons {
                const inline static std::string zh_name = "拖斗";
            };

            // *INDENT-OFF*
            struct Devastator : virtual Combiners<
                Scrapper,
                Bonecrusher,
                Scavenger,
                Mixmaster,
                Hook,
                LongHaul
            >, virtual Decepticons {
                const inline static std::string zh_name = "大力神";
            };
            // *INDENT-ON*
        }

        inline namespace __Insecticons
        {
            struct Shrapnel : virtual Insecticons {
                const inline static std::string zh_name = "弹片";
            };

            struct Bombshell : virtual Insecticons {
                const inline static std::string zh_name = "炸弹";
            };

            struct Kickback : virtual Insecticons {
                const inline static std::string zh_name = "反冲";
            };
        }
    }
}
