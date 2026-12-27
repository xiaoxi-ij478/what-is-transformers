#include <string>
#include <tuple>
#include <type_traits>

#include "config.h"

static_assert(
    (FRENZY_IS_BLUE && !RUMBLE_IS_BLUE) ||
    (!FRENZY_IS_BLUE && RUMBLE_IS_BLUE),
    "define only rumble or frenzy as blue"
);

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

#define ZH_NAME(name) const inline static std::string zh_name = name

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
            ZH_NAME("变形金刚");

            virtual ~Transformers() = default;

            virtual void transform() = 0;
        };

        struct Autobots : virtual Transformers {
            ZH_NAME("汽车人");
        };

        struct Decepticons : virtual Transformers {
            ZH_NAME("霸天虎");
        };

        struct MultiChangers : virtual Transformers {
            // i have no idea what its chinese name is
            using Transformers::transform;

            virtual void transform(unsigned type) = 0;
        };

        struct TripleChangers : virtual MultiChangers {
            ZH_NAME("三变金刚");
        };

        template<typename... Members>
        struct Combiners : virtual Transformers {
            // to disallow something like `Combiners<int, float>`
            static_assert(
                std::conjunction_v<std::is_base_of<Transformers, Members>...>,
                "Combiner members must be all transformers"
            );

            ZH_NAME("合体金刚");
            std::tuple<Members&...> members;

            Combiners(Members&... members) : members(members...) {}
        };

        // disallow creating combiners with no members
        template<> struct Combiners<>;

        template<unsigned Index, typename CombinerType>
        struct combiner_member {
            using type =
                std::remove_reference_t<std::tuple_element_t<Index, decltype(CombinerType::members)>>;
        };

        template<unsigned Index, typename CombinerType>
        using combiner_member_t =
            typename combiner_member<Index, CombinerType>::type;

        template<Color c>
        struct Seeker : virtual Decepticons {
            // i use the name from wechat official account
            ZH_NAME("追踪者");

            constexpr static Color color = c;
        };

        struct Constructicons : virtual Decepticons {
            ZH_NAME("挖地虎");
        };

        struct Stunticons : virtual Decepticons {
            ZH_NAME("飞虎队");
        };

        struct Insecticons : virtual Decepticons {
            ZH_NAME("机器昆虫");
        };

        struct Reflectors : virtual Decepticons {
            ZH_NAME("照相机");
        };

        struct Dinobots : virtual Autobots {
            ZH_NAME("机器恐龙");
        };
    }

    // NVIDIA® Inside
    inline namespace __NVIDIAInside
    {
        struct OptimusPrime : virtual Autobots {
            ZH_NAME("擎天柱");
        };

        struct Bumblebee : virtual Autobots {
            ZH_NAME("大黄蜂");
        };

        struct Ironhide : virtual Autobots {
            ZH_NAME("铁皮");
        };
    }

    inline namespace __Autobots
    {
        struct Jetfire : virtual Autobots {
            ZH_NAME("天火");
        };

        struct Jazz : virtual Autobots {
            ZH_NAME("爵士");
        };

        struct Sideswipe : virtual Autobots {
            ZH_NAME("横炮");
        };

        struct Wheeljack : virtual Autobots {
            ZH_NAME("千斤顶");
        };

        struct Prowl : virtual Autobots {
            ZH_NAME("警车");
        };

        struct RedAlert : virtual Autobots {
            ZH_NAME("红色警报");
        };

        struct Mirage : virtual Autobots {
            ZH_NAME("幻影");
        };

        struct Ratcher : virtual Autobots {
            ZH_NAME("救护车");
        };

        struct Smokescreen : virtual Autobots {
            ZH_NAME("烟幕");
        };

        struct Bluestreak : virtual Autobots {
            ZH_NAME("蓝霹雳");
        };

        struct Hoist : virtual Autobots {
            ZH_NAME("滑车");
        };

        struct Grapple : virtual Autobots {
            ZH_NAME("吊车");
        };

        struct Hound : virtual Autobots {
            ZH_NAME("探长");
        };

        struct Cliffjumper : virtual Autobots {
            ZH_NAME("飞过山");
        };

        struct Gears : virtual Autobots {
            ZH_NAME("变速箱");
        };

        struct Perceptor : virtual Autobots {
            ZH_NAME("感知器");
        };

        struct Skids : virtual Autobots {
            ZH_NAME("刹车");
        };

        struct Tracks : virtual Autobots {
            ZH_NAME("轮胎");
        };

        struct Powerglide : virtual Autobots {
            ZH_NAME("滑翔机");
        };

        struct Beachcomber : virtual Autobots {
            ZH_NAME("巨浪");
        };

        struct Brawn : virtual Autobots {
            ZH_NAME("大汉");
        };

        struct Cosmos : virtual Autobots {
            ZH_NAME("宇宙飞碟");
        };

        struct Huffer : virtual Autobots {
            ZH_NAME("鲁莽");
        };

        struct Inferno : virtual Autobots {
            ZH_NAME("消防车");
        };

        struct OmegaSupreme : virtual Autobots {
            ZH_NAME("大力金刚");
        };

        struct Blaster : virtual Autobots {
            ZH_NAME("录音机");

            template<Color c>
            struct Cassettes : virtual Autobots {
                constexpr static Color color = c;
            };
        };

        inline namespace __Dinobots
        {
            struct Grimlock : virtual Dinobots {
                ZH_NAME("钢锁");
            };

            struct Sludge : virtual Dinobots {
                ZH_NAME("淤泥");
            };

            struct Snarl : virtual Dinobots {
                ZH_NAME("嚎叫");
            };

            struct Slag : virtual Dinobots {
                ZH_NAME("铁渣");
            };

            struct Swoop : virtual Dinobots {
                ZH_NAME("飞标");
            };
        }
    }

    inline namespace __Decepticons
    {
        struct Megatron : virtual Decepticons {
            ZH_NAME("威震天");
        };

        struct Soundwave : virtual Decepticons {
            ZH_NAME("声波");

            // because Blaster also has cassettes, we define Soundwave's
            // cassettes inside his own class
            template<Color c>
            struct Cassettes : virtual Decepticons {
                constexpr static Color color = c;
            };

            // *INDENT-OFF*
            struct Rumble :
                virtual Cassettes<RUMBLE_IS_BLUE ? Color::Blue : Color::Red> {
                ZH_NAME("轰隆隆");
            };

            struct Frenzy :
                virtual Cassettes<FRENZY_IS_BLUE ? Color::Blue : Color::Red> {
                ZH_NAME("迷乱");
            };
            // *INDENT-ON*

            struct Ravage : virtual Cassettes<Color::Black> {
                ZH_NAME("机器狗");
            };

            struct Laserbeak : virtual Cassettes<Color::Red> {
                ZH_NAME("激光鸟");
            };

            struct Buzzsaw : virtual Cassettes<Color::Yellow> {
                ZH_NAME("圆锯鸟");
            };

            struct Ratbat : virtual Cassettes<Color::Purple> {
                ZH_NAME("机器蝙蝠");
            };
        };

        struct Shockwave : virtual Decepticons {
            ZH_NAME("震荡波");
        };

        inline namespace __Seekers
        {
            // yes, Starscream can be recolored MILLIONS of times so we use template
            template<Color c = Color::Red>
            struct Starscream : virtual Seeker<c> {
                ZH_NAME("红蜘蛛");
            };

            template<Color c = Color::Blue>
            struct Thundercracker : virtual Seeker<c> {
                ZH_NAME("惊天雷");
            };

            template<Color c = Color::Purple>
            struct Skywrap : virtual Seeker<c> {
                ZH_NAME("闹翻天");
            };
        }

        inline namespace __TripleChangers
        {
            struct Blitzwing : virtual TripleChangers, virtual Decepticons {
                ZH_NAME("闪电");
            };

            struct Astrotrain : virtual TripleChangers, virtual Decepticons {
                ZH_NAME("大火车");
            };
        }

        inline namespace __Constructicons
        {
            struct Scrapper : virtual Constructicons {
                ZH_NAME("铲土机");
            };

            struct Bonecrusher : virtual Constructicons {
                ZH_NAME("碾压机");
            };

            struct Scavenger : virtual Constructicons {
                ZH_NAME("清扫机");
            };

            struct Mixmaster : virtual Constructicons {
                ZH_NAME("搅拌机");
            };

            struct Hook : virtual Constructicons {
                ZH_NAME("吊钩");
            };

            struct LongHaul : virtual Constructicons {
                ZH_NAME("拖斗");
            };

            struct Devastator :
                virtual Combiners<Scrapper, Bonecrusher, Scavenger, Mixmaster, Hook, LongHaul>,
                virtual Decepticons {
                using Combiners::Combiners;

                ZH_NAME("大力神");
            };
        }

        inline namespace __Stunticons
        {
            struct Motormaster : virtual Stunticons {
                ZH_NAME("汽车大师");
            };

            struct Breakdown : virtual Stunticons {
                ZH_NAME("打击");
            };

            struct DeadEnd : virtual Stunticons {
                ZH_NAME("封锁");
            };

            struct DragStrip : virtual Stunticons {
                ZH_NAME("抢劫");
            };

            struct Wildrider : virtual Stunticons {
                ZH_NAME("莽撞");
            };

            struct Menasor :
                virtual Combiners<Motormaster, Breakdown, DeadEnd, DragStrip, Wildrider>,
                virtual Decepticons {
                using Combiners::Combiners;

                ZH_NAME("飞天虎");
            };
        }

        inline namespace __Insecticons
        {
            struct Shrapnel : virtual Insecticons {
                ZH_NAME("弹片");
            };

            struct Bombshell : virtual Insecticons {
                ZH_NAME("炸弹");
            };

            struct Kickback : virtual Insecticons {
                ZH_NAME("反冲");
            };
        }

        inline namespace __Reflectors
        {
            struct Viewfinder : virtual Reflectors {
                ZH_NAME("反光镜");
            };

            struct Spectro : virtual Reflectors {
                ZH_NAME("快门");
            };

            struct Spyglass : virtual Reflectors {
                ZH_NAME("闪光灯");
            };
        }
    }
}

#undef ZH_NAME
