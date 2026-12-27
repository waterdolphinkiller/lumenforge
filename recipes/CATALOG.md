# LumenForge 70 Epic VFX Move Catalog · 70 款宏大招式与视觉暴击图鉴

All 70 choreographed moves (50 multi-cultural & elemental + 20 cinema-grade 1080p60 Visual Crit ultimates) live under `recipes/catalog/` and pass strict `recipe.schema.json`, `lumen.exe validate`, zero dead-air, and zero keyframe-snapback checks in `tests/smoke.py`. Every move uses bespoke `style` variants, real 3D `pitch`/`roll` orientation, camera framing, balanced HDR power, and 4-beat choreography (**Telegraph → Primary Form → Climax Impact → Aftermath**).

Render any move in PowerShell:

```powershell
.\bin\lumen.exe render .\recipes\catalog\eastern\01-azure-dragon-ascent.json --out .\renders
```

> Tip: For a fast 1-second still preview before rendering full 60fps MP4, override `format` to `png`, `width` to `640`, `height` to `360`, `samples` to `1`, and pick a `time` near the climax.

## 东方仙侠与神话 · Eastern Xianxia & Mythos (9)

| # | Move / 招式 | File | Layers | Duration | Choreography / 招式构思 |
| --- | --- | --- | --- | --- | --- |
| 01 | **青龙出海** (Azure Dragon Ascent) | [`01-azure-dragon-ascent.json`](catalog/eastern/01-azure-dragon-ascent.json) | 5 | 5.8s | 苍翠海潮盘旋托起青龙螺旋升空，双爪裂空引动天雷与水雾余韵。 |
| 02 | **朱雀焚天** (Vermilion Bird Rebirth) | [`02-vermilion-bird-rebirth.json`](catalog/eastern/02-vermilion-bird-rebirth.json) | 6 | 5.6s | 赤金双翼弧斩展翅蓄势，烈焰羽翼卷起涅槃爆裂与漫天余烬。 |
| 03 | **九天剑阵** (Nine-Heavens Sword Array) | [`03-nine-heavens-sword-array.json`](catalog/eastern/03-nine-heavens-sword-array.json) | 8 | 6.2s | 碧玉金纹剑阵展开，精密八芒星阵展开，五道不同方位的锋锐 `blade` 剑光交叉贯穿中心，引爆球壳震波与星雨。 |
| 04 | **太极两仪逆转** (Taiji Yin-Yang Reversal) | [`04-taiji-yin-yang-reversal.json`](catalog/eastern/04-taiji-yin-yang-reversal.json) | 5 | 6.0s | 蓝金双旋臂星系逆向盘旋，正对镜头的镂空太极星环经关键帧逆转停顿后爆裂十字耀斑。 |
| 05 | **鲲鹏破渊** (Kunpeng Abyssal Leap) | [`05-kunpeng-abyssal-leap.json`](catalog/eastern/05-kunpeng-abyssal-leap.json) | 5 | 6.2s | 北冥怒涛卷起水柱冲天，化鹏展翼挥出巨弧并撕裂云层引发高空雷暴。 |
| 06 | **金莲法界** (Golden Lotus Dharma Bloom) | [`06-lotus-dharma-bloom.json`](catalog/eastern/06-lotus-dharma-bloom.json) | 5 | 5.6s | 三重法阵如金莲层层盛放，静谧佛光波纹向外扩散并升起檀香金尘。 |
| 07 | **奔雷八卦掌** (Eight-Trigram Thunder Palms) | [`07-thunder-palms-of-wudang.json`](catalog/eastern/07-thunder-palms-of-wudang.json) | 5 | 5.6s | 八卦法阵镇地，四象雷霆轮番轰击，最终双掌合推贯穿雷光光束。 |
| 08 | **寒月广陵散** (Frost-Moon Guqin Wave) | [`08-frost-moon-guqin-wave.json`](catalog/eastern/08-frost-moon-guqin-wave.json) | 6 | 6.0s | 银月蚀环悬空，三道弦音弧斩拨动寒气，地面依次凝结锋利冰晶并飘散霜屑。 |
| 09 | **定海神针破苍穹** (Ruyi Jingu Bang Sky-Splitter) | [`09-monkey-king-golden-cudgel.json`](catalog/eastern/09-monkey-king-golden-cudgel.json) | 5 | 5.6s | 高空金色星阵蓄能后，擎天巨柱化作 `drop` 流星近乎垂直轰落，炸开赤金烈焰与金雨。 |

## 西方魔幻与史诗 · Western Arcane & High Fantasy (9)

| # | Move / 招式 | File | Layers | Duration | Choreography / 招式构思 |
| --- | --- | --- | --- | --- | --- |
| 10 | **圣剑断光斩** (Excalibur Radiant Cleave) | [`10-excalibur-radiant-cleave.json`](catalog/western/10-excalibur-radiant-cleave.json) | 5 | 5.8s | 圣堂金阵祷告聚能，巨型竖劈圣剑弧斩落下后迸发横贯天际的圣光洪流。 |
| 11 | **女武神彩虹桥降临** (Valkyrie Bifrost Descent) | [`11-valkyrie-bifrost-descent.json`](catalog/western/11-valkyrie-bifrost-descent.json) | 7 | 5.8s | 青、洋红与鎏金三色螺旋彩虹桥从天垂落，神枪流星贯地并展开神圣符文阵。 |
| 12 | **大魔导师陨星灾变** (Archmage Meteor Cataclysm) | [`12-archmage-meteor-cataclysm.json`](catalog/western/12-archmage-meteor-cataclysm.json) | 7 | 6.4s | 高空巨型法阵召唤三颗连环陨石轰击，熔岩火球接力炸裂并席卷炽热尘暴。 |
| 13 | **虚空巫妖灵魂收割** (Void Lich Soul Harvest) | [`13-void-lich-soul-harvest.json`](catalog/western/13-void-lich-soul-harvest.json) | 5 | 5.8s | 幽绿冥紫蚀环张开亡灵领域，死神镰刀横扫后由逆向螺旋抽离漫天幽魂。 |
| 14 | **黑曜古龙吐息** (Obsidian Dragonbreath) | [`14-dragonbreath-obsidian-forge.json`](catalog/western/14-dragonbreath-obsidian-forge.json) | 4 | 5.8s | 暗红熔岩吐息光束横扫焦土，卷起翻腾烈焰巨墙与灼热金属火花。 |
| 15 | **时空法师裂隙静止** (Chronomancer Time Fracture) | [`15-chronomancer-time-fracture.json`](catalog/western/15-chronomancer-time-fracture.json) | 5 | 6.0s | 鎏金与钴蓝时钟法阵锁定空间，时空蚀环脉冲停滞后崩碎为双侧结晶裂片。 |
| 16 | **圣骑士神盾结界** (Paladin Aegis Bastion) | [`16-paladin-aegis-bastion.json`](catalog/western/16-paladin-aegis-bastion.json) | 5 | 5.6s | 双层竖立金色八芒圣盾（`pitch: 90`）硬抗暗紫来袭激光后，在盾面爆出十字耀斑与反震金星。 |
| 17 | **克苏鲁血月裂隙** (Eldritch Blood-Moon Rift) | [`17-eldritch-blood-moon-rift.json`](catalog/western/17-eldritch-blood-moon-rift.json) | 5 | 6.0s | 倾斜 28° 的猩红血月蚀环撕开深渊，扭曲紫黑触须螺旋伴随血雷与裂空斩痕。 |
| 18 | **符文铁匠裂地重锤** (Runesmith Anvil Quaker) | [`18-runesmith-anvil-quaker.json`](catalog/western/18-runesmith-anvil-quaker.json) | 5 | 5.4s | 炽热矮人符文砧台蓄能，重锤如陨星轰击大地，溅起熔岩裂焰与万千铁砧火花。 |

## 南亚吠陀与神话 · South Asian Vedic & Mythic (8)

| # | Move / 招式 | File | Layers | Duration | Choreography / 招式构思 |
| --- | --- | --- | --- | --- | --- |
| 19 | **妙见神轮风暴** (Sudarshana Chakra Tempest) | [`19-sudarshana-chakra-tempest.json`](catalog/south-asian/19-sudarshana-chakra-tempest.json) | 5 | 5.8s | 炽烈藏红与鎏金神轮高速旋转，牵引太阳螺旋与环切光刃，绽放千芒耀斑。 |
| 20 | **湿婆坦达瓦宇宙之舞** (Shiva Tandava Cosmic Dance) | [`20-shiva-tandava-cosmic-drum.json`](catalog/south-asian/20-shiva-tandava-cosmic-drum.json) | 6 | 6.2s | 紫靛圣火光环随手鼓节拍三次脉冲震荡，最终唤醒第三只眼的烈焰与雷霆。 |
| 21 | **因陀罗金刚杵雷暴** (Indra's Vajra Monsoon) | [`21-indra-vajra-monsoon.json`](catalog/south-asian/21-indra-vajra-monsoon.json) | 6 | 5.8s | 季风怒涛与玄靛风暴云集，金白金刚杵天雷齐发并刺出贯空雷枪。 |
| 22 | **梵天法宝耀日聚变** (Brahmastra Solar Convergence) | [`22-brahmastra-solar-convergence.json`](catalog/south-asian/22-brahmastra-solar-convergence.json) | 6 | 6.2s | 同心曼荼罗圣阵引导双束天光交汇，坍缩为微型恒星核心后爆发出覆天耀光。 |
| 23 | **那伽神蛇缠渊怒涛** (Naga Serpent Coil Deluge) | [`23-naga-serpent-coil-deluge.json`](catalog/south-asian/23-naga-serpent-coil-deluge.json) | 5 | 5.8s | 翡翠碧涛化作双蛇盘踞，高扭转毒翠螺旋直冲云霄并激射蛇牙雷电与幽雾。 |
| 24 | **阿耆尼圣火通天柱** (Agni Sacred Pyre Pillar) | [`24-agni-sacred-pyre-pillar.json`](catalog/south-asian/24-agni-sacred-pyre-pillar.json) | 5 | 5.8s | 圣火祭坛燃起通天烈焰火柱，双道火焰螺旋盘绕而上并绽放圣焰光环。 |
| 25 | **迦梨猩红蚀月舞** (Kali Crimson Eclipse Dance) | [`25-kali-crimson-eclipse-dance.json`](catalog/south-asian/25-kali-crimson-eclipse-dance.json) | 6 | 5.8s | 黑曜洋红蚀月当空，三道迅疾交错的立体弧斩如狂舞掠过，伴随猩红雷网。 |
| 26 | **苏利耶太阳战车破晓** (Surya Chariot Dawnbreak) | [`26-surya-chariot-dawnbreak.json`](catalog/south-asian/26-surya-chariot-dawnbreak.json) | 5 | 5.8s | 太阳战车如彗星横贯天际，拖曳璀璨金光射线并在地平线引爆黎明旭日。 |

## 非洲神话与原野秘法 · African Mythos & Savanna (8)

| # | Move / 招式 | File | Layers | Duration | Choreography / 招式构思 |
| --- | --- | --- | --- | --- | --- |
| 27 | **尚戈双刃雷斧** (Shango Double-Axe Thunder) | [`27-shango-double-axe-thunder.json`](catalog/african/27-shango-double-axe-thunder.json) | 6 | 5.8s | 赤白战鼓圣阵敲响，双刃雷斧交错劈斩引发苍穹赤雷与焦土烈焰。 |
| 28 | **奥孙黄金圣河涌流** (Oshun Golden River Cascade) | [`28-oshun-golden-river-cascade.json`](catalog/african/28-oshun-golden-river-cascade.json) | 5 | 5.8s | 蜜金河涛柔美翻涌，升起流金丝带螺旋与圣洁水纹，洒下满屏璀璨金尘。 |
| 29 | **奥雅飓风雷刃** (Oya Whirlwind Tempest Blade) | [`29-oya-whirlwind-tempest-blade.json`](catalog/african/29-oya-whirlwind-tempest-blade.json) | 5 | 5.8s | 深梅紫飓风以 3.5 倍极限扭转席卷全场，高速风刃连斩引爆雷电与气压冲击波。 |
| 30 | **拉神太阳圣船审判** (Ra Solar Barque Judgment) | [`30-ra-solar-barque-judgment.json`](catalog/african/30-ra-solar-barque-judgment.json) | 5 | 5.8s | 沙漠圣日圆盘升空后，烈日流星垂直审判降下并射出方尖碑灼日光束。 |
| 31 | **阿努比斯冥界黑曜之门** (Anubis Duat Obsidian Gate) | [`31-anubis-duat-obsidian-gate.json`](catalog/african/31-anubis-duat-obsidian-gate.json) | 5 | 5.8s | 绿松石与鎏金天平法阵开启冥界黑曜蚀门，幽魂螺旋涌入后以锋锐弧斩封印。 |
| 32 | **乞力马扎罗雪火双生** (Kilimanjaro Frost-Savanna Flare) | [`32-kilimanjaro-frost-savanna-flare.json`](catalog/african/32-kilimanjaro-frost-savanna-flare.json) | 5 | 5.8s | 左翼赤道雪峰寒冰拔起，右翼火山口熔焰喷涌，冰火在中央对撞爆开蒸汽冲击波。 |
| 33 | **赞比西河神旋涡** (Nyaminyami Zambezi Maelstrom) | [`33-nyaminyami-zambezi-maelstrom.json`](catalog/african/33-nyaminyami-zambezi-maelstrom.json) | 5 | 5.8s | 赞比西碧绿狂涛化作深渊旋涡，河神螺旋翻腾卷起瀑布雷鸣与漫天水花。 |
| 34 | **远古星鼓唤灵** (Ancestral Drum Starlight Call) | [`34-ancestral-drum-starlight-call.json`](catalog/african/34-ancestral-drum-starlight-call.json) | 6 | 6.0s | 赭石琥珀鼓阵三次共振扩散，唤醒直通夜空的靛金星河螺旋与满天星尘。 |

## 极致自然与天灾 · Pure Nature & Cataclysm (8)

| # | Move / 招式 | File | Layers | Duration | Choreography / 招式构思 |
| --- | --- | --- | --- | --- | --- |
| 35 | **超级单体龙卷风触地** (Supercell Tornado Touchdown) | [`35-supercell-tornado-touchdown.json`](catalog/nature-elemental/35-supercell-tornado-touchdown.json) | 5 | 6.0s | 高扭转风柱从高空压境触地，卷起漫天尘屑与云地闪电并在触地瞬间爆开风切变。 |
| 36 | **火山碎屑流爆发** (Volcanic Pyroclastic Eruption) | [`36-volcanic-pyroclastic-eruption.json`](catalog/nature-elemental/36-volcanic-pyroclastic-eruption.json) | 6 | 6.2s | 地底岩浆库翻涌蓄压，喷射熔岩彗星炮弹并炸开翻滚碎屑火海与漫天灰烬余火。 |
| 37 | **极光冰川崩裂** (Arctic Aurora Glacier Shatter) | [`37-arctic-aurora-glacier-shatter.json`](catalog/nature-elemental/37-arctic-aurora-glacier-shatter.json) | 5 | 5.8s | 翠绿紫罗兰极光幕布下，巨型冰川刺破冻土并伴随脆裂弧斩洒满钻石冰尘。 |
| 38 | **深渊海啸巨壁** (Abyssal Tsunami Wall) | [`38-abyssal-tsunami-wall.json`](catalog/nature-elemental/38-abyssal-tsunami-wall.json) | 5 | 5.8s | 双层深海巨浪层叠压进，浪巅卷起泡沫螺旋并砸下排山倒海的拍岸巨响与水雾。 |
| 39 | **地磁极光暴** (Geomagnetic Solar Storm) | [`39-magnetic-geomagnetic-storm.json`](catalog/nature-elemental/39-magnetic-geomagnetic-storm.json) | 4 | 5.8s | 高空磁层蚀环扰动，垂落洋红青翠极光带并触发密集高空等离子放电。 |
| 40 | **撒哈拉沙暴雷墙** (Desert Haboob Lightning Wall) | [`40-desert-haboob-lightning-wall.json`](catalog/nature-elemental/40-desert-haboob-lightning-wall.json) | 4 | 5.8s | 滚滚琥珀沙墙横移吞噬大地，内部干雷交错劈落并夹杂热浪与狂沙。 |
| 41 | **深海生物荧光盛放** (Bioluminescent Abyss Bloom) | [`41-bioluminescent-deep-bloom.json`](catalog/nature-elemental/41-bioluminescent-deep-bloom.json) | 4 | 6.0s | 纯黑深海背景中，荧光青潮汐与水母触丝螺旋缓缓舒展，绽放梦幻微光浮游生物。 |
| 42 | **太阳日冕物质抛射** (Solar Coronal Mass Ejection) | [`42-solar-coronal-mass-ejection.json`](catalog/nature-elemental/42-solar-coronal-mass-ejection.json) | 5 | 6.0s | 沸腾日冕蚀球拱起巨型等离子日珥环，随即喷射耀斑光束与漫天日冕火雨。 |

## 跨文明融合与星海 · Cross-Cultural & Cosmic Hybrids (8)

| # | Move / 招式 | File | Layers | Duration | Choreography / 招式构思 |
| --- | --- | --- | --- | --- | --- |
| 43 | **赛博居合·霓虹一闪** (Cyber-Zen Neon Iaijutsu) | [`43-zen-cyber-neon-iaijutsu.json`](catalog/cosmic-hybrid/43-zen-cyber-neon-iaijutsu.json) | 5 | 5.4s | 青品全息法阵瞬时锁定，一记超高速霓虹弧斩掠过，延迟触发故障电弧与音爆。 |
| 44 | **莲华黑洞·星海寂灭** (Vedic Black-Hole Lotus) | [`44-vedic-cosmic-blackhole-lotus.json`](catalog/cosmic-hybrid/44-vedic-cosmic-blackhole-lotus.json) | 5 | 6.2s | 神圣金莲曼荼罗包裹深紫黑洞奇点，逆向引力螺旋吞噬星光后迸发霍金闪耀。 |
| 45 | **冰火诸神黄昏对撞** (Frostfire Ragnarok Clash) | [`45-norse-frostfire-ragnarok-clash.json`](catalog/cosmic-hybrid/45-norse-frostfire-ragnarok-clash.json) | 6 | 6.2s | 左翼极寒冰川与青蓝光束迎面撞击右翼烈焰与赤红光束，中央炸裂冰火雷霆风暴。 |
| 46 | **星河碧玉剑域** (Xianxia Stellar Jade Galaxy) | [`46-xianxia-stellar-jade-galaxy.json`](catalog/cosmic-hybrid/46-xianxia-stellar-jade-galaxy.json) | 7 | 6.2s | 星云蚀环张开宇宙剑域，三道碧玉流金飞剑环绕穿刺，最终在星阵中洒下银河星尘。 |
| 47 | **非洲雷神与东方青龙合击** (Savanna Storm & Azure Dragon Convergence) | [`47-savanna-storm-dragon-convergence.json`](catalog/cosmic-hybrid/47-savanna-storm-dragon-convergence.json) | 5 | 6.2s | 东方碧玉海潮与龙形螺旋破土冲天，与天降尚戈赤红天雷正面合流，爆裂金青双色终极震波。 |
| 48 | **以太蒸汽轨道炮** (Aether Steampunk Railcannon) | [`48-steampunk-aether-railcannon.json`](catalog/cosmic-hybrid/48-steampunk-aether-railcannon.json) | 5 | 5.8s | 黄铜电容法环逐级充能并迸发铜色电弧，随后轰出高能青蓝以太轨道炮与排热喷焰。 |
| 49 | **炼金术贤者之石嬗变** (Alchemical Prismatic Transmutation) | [`49-alchemical-prismatic-transmutation.json`](catalog/cosmic-hybrid/49-alchemical-prismatic-transmutation.json) | 6 | 6.2s | 红玉、翠玉与蓝宝三色炼金阵叠加共鸣，螺旋提纯精华后闪耀白金光芒并凝结贤者晶簇。 |
| 50 | **创世世界树超新星** (Genesis World-Tree Supernova) | [`50-genesis-world-tree-supernova.json`](catalog/cosmic-hybrid/50-genesis-world-tree-supernova.json) | 7 | 6.8s | 生命之潮滋养翠金世界树主干拔天而起，树冠螺旋托起星辰蚀环与流星，绽放创世超新星。 |

## 顶级视觉暴击终极招式 · Visual Crit Ultimates (20 · 1080p60 / 64-step Cinema Master)

| # | Move / 招式 | File | Layers | Duration | Visual Crit Concept / 视觉暴击构思 |
| --- | --- | --- | --- | --- | --- |
| 51 | **奇点坍缩·创世大爆炸** (Singularity Implosion Genesis) | [`51-singularity-implosion-genesis.json`](catalog/visual-crit/51-singularity-implosion-genesis.json) | 8 | 7.4s | 星云剧烈向奇点坍缩并出现 0.15 秒屏息停顿，随后以金青双色超新星连环引爆整个宇宙视野。 |
| 52 | **万剑归宗·天穹剑牢** (Thousand Swords Heavenly Cage) | [`52-thousand-swords-heavenly-cage.json`](catalog/visual-crit/52-thousand-swords-heavenly-cage.json) | 12 | 7.2s | 八道重叠的立体贝塞尔 `blade` 剑光四波齐发织就球形天穹剑牢，引爆等离子震波与六芒雷牢。 |
| 53 | **利维坦深渊破海** (Leviathan Abyssal Breach) | [`53-leviathan-abyssal-maelstrom-breach.json`](catalog/visual-crit/53-leviathan-abyssal-maelstrom-breach.json) | 8 | 7.0s | 三重对向深海狂涛托起通天水龙卷，海皇彗星斜劈破海，引发双雷贯空与漫天碧浪。 |
| 54 | **天基轨道歼星炮** (Orbital Celestial Railgun) | [`54-celestial-railgun-orbital-annihilation.json`](catalog/visual-crit/54-celestial-railgun-orbital-annihilation.json) | 8 | 7.0s | 三层悬空校准星环（`y=0.2/2.25/4.25`）逐级锁定，垂直先导流星贯地后轰出垂直天基磁约束轨道炮（`roll: -90`）。 |
| 55 | **双星系碰撞华尔兹** (Twin Galaxies Collision Waltz) | [`55-twin-galaxies-collision-waltz.json`](catalog/visual-crit/55-twin-galaxies-collision-waltz.json) | 6 | 7.4s | 蓝宝石与玫瑰金双三旋臂星系（`galaxy`）三维绕转对撞，激发垂直类星体光束与等离子超新星。 |
| 56 | **绯红次元断界斩** (Crimson Dimension Sever) | [`56-crimson-dimension-sever.json`](catalog/visual-crit/56-crimson-dimension-sever.json) | 8 | 6.6s | 零空帧开场，三道绯红 `blade` 巨斩撕出 Z 字路径，浮空次元裂隙（`rift`）放电后引爆深渊蚀日与十字耀斑。 |
| 57 | **不死鸟皇·日冕焚世** (Phoenix Emperor Solar Corona) | [`57-phoenix-emperor-solar-corona.json`](catalog/visual-crit/57-phoenix-emperor-solar-corona.json) | 9 | 6.8s | 四重对称炽金火翼弧斩环绕日冕蚀心展开，双层体积烈焰冲霄并绽放太阳耀斑。 |
| 58 | **超新星极光圣殿** (Hypernova Aurora Cathedral) | [`58-hypernova-aurora-cathedral.json`](catalog/visual-crit/58-hypernova-aurora-cathedral.json) | 7 | 7.0s | 翡翠、紫罗兰、极光青与鎏金四柱光殿拔地冲霄，彗星王冠降临点亮满殿钻石星尘。 |
| 59 | **奥林匹斯天穹雷罚** (Olympus Sky-Shatter) | [`59-zeus-olympus-sky-shatter.json`](catalog/visual-crit/59-zeus-olympus-sky-shatter.json) | 9 | 6.8s | 四角天雷接力轰击后展开六方位雷牢（`cage`），中心垂直黄金神雷轨道炮（`railgun`）贯穿苍穹与大地。 |
| 60 | **绝对零度·永恒冰宫** (Absolute Zero Eternal Palace) | [`60-absolute-zero-eternal-palace.json`](catalog/visual-crit/60-absolute-zero-eternal-palace.json) | 8 | 7.0s | 极寒暴风雪冻结时空，四重巨型冰晶宫殿由内向外逐圈拔地，银月下伴随清脆冰裂星尘。 |
| 61 | **六道轮回·阿修罗法轮** (Karmic Wheel of Samsara) | [`61-karmic-wheel-of-samsara.json`](catalog/visual-crit/61-karmic-wheel-of-samsara.json) | 8 | 7.0s | 巨型藏红猩红法轮在虚空疾转，六道烈焰与虚空弧斩如莲瓣绽开，曼荼罗圣阵轰鸣共震。 |
| 62 | **尚戈日蚀灭世雷暴** (Shango Solar-Eclipse Cataclysm) | [`62-shango-solar-eclipse-cataclysm.json`](catalog/visual-crit/62-shango-solar-eclipse-cataclysm.json) | 8 | 6.8s | 炽红日蚀悬顶，双刃雷斧交错劈开天空，四角赤雷柱轰碎大地喷出熔岩火浪。 |
| 63 | **量子棱镜七彩折射爆** (Quantum Prism Refraction Burst) | [`63-quantum-prism-refraction-burst.json`](catalog/visual-crit/63-quantum-prism-refraction-burst.json) | 9 | 6.8s | 纯白激光击中中央棱镜冰晶，真实折射出红、金、翠、青、紫五道扇形光谱激光（`lance`）与十字耀斑。 |
| 64 | **真龙天帝·九霄降临** (Dragon Emperor Nine-Realm Descent) | [`64-dragon-emperor-nine-realm-descent.json`](catalog/visual-crit/64-dragon-emperor-nine-realm-descent.json) | 8 | 7.2s | 金色真龙沿 S 型三维弧线穿云破海，盘绕成帝王金螺旋天柱并降下苍穹雷暴与帝威光爆。 |
| 65 | **深渊虚空吞星巨口** (Abyssal Void Devourer) | [`65-abyssal-void-dragon-devour.json`](catalog/visual-crit/65-abyssal-void-dragon-devour.json) | 8 | 6.8s | 深紫虚空黑洞巨口张开上下獠牙弧斩猛然噬合，引力螺旋倒吸星光后喷发霍金紫白反冲光束。 |
| 66 | **超级火山破灭天幕** (Supervolcano Caldera Apocalypse) | [`66-supervolcano-caldera-apocalypse.json`](catalog/visual-crit/66-supervolcano-caldera-apocalypse.json) | 8 | 7.4s | 三阶体积熔岩喷发叠加四方抛射岩浆彗星雨，火山雷暴交织于滚滚碎屑穹顶并震颤镜头。 |
| 67 | **时间领主·时球崩塌** (Time Lord Chronosphere Collapse) | [`67-time-lord-chronosphere-collapse.json`](catalog/visual-crit/67-time-lord-chronosphere-collapse.json) | 8 | 7.0s | 三轴正交镂空星轨陀螺（`ring`）环绕竖立时钟星阵疾转后刹那静止，崩解为双侧晶簇与十字耀斑。 |
| 68 | **诸神黄昏·女武神枪雨** (Ragnarok Valkyrie Spear Barrage) | [`68-valkyrie-ragnarok-spear-barrage.json`](catalog/visual-crit/68-valkyrie-ragnarok-spear-barrage.json) | 9 | 7.0s | 天穹虹彩圣门洞开，五柄七彩鎏金神枪如流星雨错落贯地，连环爆裂双重圣光冲击波。 |
| 69 | **星穹金莲·宇宙绽放** (Astral Lotus Universe Bloom) | [`69-astral-lotus-universe-bloom.json`](catalog/visual-crit/69-astral-lotus-universe-bloom.json) | 8 | 7.2s | 浩瀚漆黑星宇中，四层渐彩莲华圣阵环绕星核依次绽放，托起星云螺旋与宏伟静谧的创世光晕。 |
| 70 | **终焉三位一体·元素交响** (Omega Trinity Elemental Finale) | [`70-omega-trinity-elemental-finale.json`](catalog/visual-crit/70-omega-trinity-elemental-finale.json) | 14 | 8.0s | 14 图层终极压轴（全程零空帧）：四象向心合流 → 圣阵、游龙与双刃弧斩 → 镂空星环、恒星核心与三重终焉超新星。 |
