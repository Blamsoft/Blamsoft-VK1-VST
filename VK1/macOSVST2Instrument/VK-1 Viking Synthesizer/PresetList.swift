//
//  PresetList.swift
//  VK-1 Viking Synthesizer
//
//  Created by Andrew John Best on 11/13/17.
//

import Cocoa

public class PresetList: NSObject {
    var bridge: bridge_t
    
    init(bridge: bridge_t) {
        self.bridge = bridge
    }
    
    func presentPresetList(view: NSView) {
        let menu = NSMenu(title: "Popup")
        
        let DefaultMenuItem = NSMenuItem(title: "Default", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        DefaultMenuItem.tag = 0
        DefaultMenuItem.target = self
        menu.addItem(DefaultMenuItem)
        
        // %GENERATE_PRESETS%

        let BassMenuItem = NSMenuItem(title: "Bass", action: nil, keyEquivalent: "")
        BassMenuItem.tag = 0
        BassMenuItem.target = self
        menu.addItem(BassMenuItem)
        let BassMenu = NSMenu(title: "Bass")
        menu.setSubmenu(BassMenu, for:BassMenuItem)

        let Bass80sBassMenuItem = NSMenuItem(title: "80s Bass", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        Bass80sBassMenuItem.tag = 1
        Bass80sBassMenuItem.target = self
        BassMenu.addItem(Bass80sBassMenuItem);
        let BassAcceleratorMenuItem = NSMenuItem(title: "Accelerator", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        BassAcceleratorMenuItem.tag = 2
        BassAcceleratorMenuItem.target = self
        BassMenu.addItem(BassAcceleratorMenuItem);
        let BassBassicMenuItem = NSMenuItem(title: "Bassic", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        BassBassicMenuItem.tag = 3
        BassBassicMenuItem.target = self
        BassMenu.addItem(BassBassicMenuItem);
        let BassBigBottomMenuItem = NSMenuItem(title: "Big Bottom", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        BassBigBottomMenuItem.tag = 4
        BassBigBottomMenuItem.target = self
        BassMenu.addItem(BassBigBottomMenuItem);
        let BassBombassticMenuItem = NSMenuItem(title: "Bombasstic", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        BassBombassticMenuItem.tag = 5
        BassBombassticMenuItem.target = self
        BassMenu.addItem(BassBombassticMenuItem);
        let BassBrightBassMenuItem = NSMenuItem(title: "Bright Bass", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        BassBrightBassMenuItem.tag = 6
        BassBrightBassMenuItem.target = self
        BassMenu.addItem(BassBrightBassMenuItem);
        let BassClassicTalkingMenuItem = NSMenuItem(title: "Classic Talking", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        BassClassicTalkingMenuItem.tag = 7
        BassClassicTalkingMenuItem.target = self
        BassMenu.addItem(BassClassicTalkingMenuItem);
        let BassDestructoidMenuItem = NSMenuItem(title: "Destructoid", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        BassDestructoidMenuItem.tag = 8
        BassDestructoidMenuItem.target = self
        BassMenu.addItem(BassDestructoidMenuItem);
        let BassDetunedDoubleMenuItem = NSMenuItem(title: "Detuned Double", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        BassDetunedDoubleMenuItem.tag = 9
        BassDetunedDoubleMenuItem.target = self
        BassMenu.addItem(BassDetunedDoubleMenuItem);
        let BassDirtyBassMenuItem = NSMenuItem(title: "Dirty Bass", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        BassDirtyBassMenuItem.tag = 10
        BassDirtyBassMenuItem.target = self
        BassMenu.addItem(BassDirtyBassMenuItem);
        let BassDoubleDeckerMenuItem = NSMenuItem(title: "Double Decker", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        BassDoubleDeckerMenuItem.tag = 11
        BassDoubleDeckerMenuItem.target = self
        BassMenu.addItem(BassDoubleDeckerMenuItem);
        let BassFisticuffsMenuItem = NSMenuItem(title: "Fisticuffs", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        BassFisticuffsMenuItem.tag = 12
        BassFisticuffsMenuItem.target = self
        BassMenu.addItem(BassFisticuffsMenuItem);
        let BassFunkyRezMenuItem = NSMenuItem(title: "Funky Rez", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        BassFunkyRezMenuItem.tag = 13
        BassFunkyRezMenuItem.target = self
        BassMenu.addItem(BassFunkyRezMenuItem);
        let BassGutPunchMenuItem = NSMenuItem(title: "Gut Punch", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        BassGutPunchMenuItem.tag = 14
        BassGutPunchMenuItem.target = self
        BassMenu.addItem(BassGutPunchMenuItem);
        let BassHiRezMenuItem = NSMenuItem(title: "Hi Rez", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        BassHiRezMenuItem.tag = 15
        BassHiRezMenuItem.target = self
        BassMenu.addItem(BassHiRezMenuItem);
        let BassHollowBassMenuItem = NSMenuItem(title: "Hollow Bass", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        BassHollowBassMenuItem.tag = 16
        BassHollowBassMenuItem.target = self
        BassMenu.addItem(BassHollowBassMenuItem);
        let BassKeeperMenuItem = NSMenuItem(title: "Keeper", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        BassKeeperMenuItem.tag = 17
        BassKeeperMenuItem.target = self
        BassMenu.addItem(BassKeeperMenuItem);
        let BassLoRezMenuItem = NSMenuItem(title: "Lo Rez", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        BassLoRezMenuItem.tag = 18
        BassLoRezMenuItem.target = self
        BassMenu.addItem(BassLoRezMenuItem);
        let BassLowProMenuItem = NSMenuItem(title: "Low Pro", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        BassLowProMenuItem.tag = 19
        BassLowProMenuItem.target = self
        BassMenu.addItem(BassLowProMenuItem);
        let BassNiceOneMenuItem = NSMenuItem(title: "Nice One", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        BassNiceOneMenuItem.tag = 20
        BassNiceOneMenuItem.target = self
        BassMenu.addItem(BassNiceOneMenuItem);
        let BassNightDriveMenuItem = NSMenuItem(title: "Night Drive", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        BassNightDriveMenuItem.tag = 21
        BassNightDriveMenuItem.target = self
        BassMenu.addItem(BassNightDriveMenuItem);
        let BassNostalgiaMenuItem = NSMenuItem(title: "Nostalgia", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        BassNostalgiaMenuItem.tag = 22
        BassNostalgiaMenuItem.target = self
        BassMenu.addItem(BassNostalgiaMenuItem);
        let BassPerkyMenuItem = NSMenuItem(title: "Perky", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        BassPerkyMenuItem.tag = 23
        BassPerkyMenuItem.target = self
        BassMenu.addItem(BassPerkyMenuItem);
        let BassSpaceBaseMenuItem = NSMenuItem(title: "Space Base", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        BassSpaceBaseMenuItem.tag = 24
        BassSpaceBaseMenuItem.target = self
        BassMenu.addItem(BassSpaceBaseMenuItem);
        let BassStereoBassMenuItem = NSMenuItem(title: "Stereo Bass", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        BassStereoBassMenuItem.tag = 25
        BassStereoBassMenuItem.target = self
        BassMenu.addItem(BassStereoBassMenuItem);
        let BassTardisTimeMenuItem = NSMenuItem(title: "Tardis Time", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        BassTardisTimeMenuItem.tag = 26
        BassTardisTimeMenuItem.target = self
        BassMenu.addItem(BassTardisTimeMenuItem);
        let BassUltrathinMenuItem = NSMenuItem(title: "Ultrathin", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        BassUltrathinMenuItem.tag = 27
        BassUltrathinMenuItem.target = self
        BassMenu.addItem(BassUltrathinMenuItem);
        let BassUprightMenuItem = NSMenuItem(title: "Upright", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        BassUprightMenuItem.tag = 28
        BassUprightMenuItem.target = self
        BassMenu.addItem(BassUprightMenuItem);

        let BrightLeadMenuItem = NSMenuItem(title: "Bright Lead", action: nil, keyEquivalent: "")
        BrightLeadMenuItem.tag = 0
        BrightLeadMenuItem.target = self
        menu.addItem(BrightLeadMenuItem)
        let BrightLeadMenu = NSMenu(title: "Bright Lead")
        menu.setSubmenu(BrightLeadMenu, for:BrightLeadMenuItem)

        let BrightLeadBigMuffMenuItem = NSMenuItem(title: "Big Muff", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        BrightLeadBigMuffMenuItem.tag = 29
        BrightLeadBigMuffMenuItem.target = self
        BrightLeadMenu.addItem(BrightLeadBigMuffMenuItem);
        let BrightLeadBlamsawMenuItem = NSMenuItem(title: "Blamsaw", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        BrightLeadBlamsawMenuItem.tag = 30
        BrightLeadBlamsawMenuItem.target = self
        BrightLeadMenu.addItem(BrightLeadBlamsawMenuItem);
        let BrightLeadBowedSawMenuItem = NSMenuItem(title: "Bowed Saw", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        BrightLeadBowedSawMenuItem.tag = 31
        BrightLeadBowedSawMenuItem.target = self
        BrightLeadMenu.addItem(BrightLeadBowedSawMenuItem);
        let BrightLeadBrokenTrimPotMenuItem = NSMenuItem(title: "Broken Trim Pot", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        BrightLeadBrokenTrimPotMenuItem.tag = 32
        BrightLeadBrokenTrimPotMenuItem.target = self
        BrightLeadMenu.addItem(BrightLeadBrokenTrimPotMenuItem);
        let BrightLeadBusyMondayMenuItem = NSMenuItem(title: "Busy Monday", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        BrightLeadBusyMondayMenuItem.tag = 33
        BrightLeadBusyMondayMenuItem.target = self
        BrightLeadMenu.addItem(BrightLeadBusyMondayMenuItem);
        let BrightLeadClassicRockMenuItem = NSMenuItem(title: "Classic Rock", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        BrightLeadClassicRockMenuItem.tag = 34
        BrightLeadClassicRockMenuItem.target = self
        BrightLeadMenu.addItem(BrightLeadClassicRockMenuItem);
        let BrightLeadCubicPowerMenuItem = NSMenuItem(title: "Cubic Power", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        BrightLeadCubicPowerMenuItem.tag = 35
        BrightLeadCubicPowerMenuItem.target = self
        BrightLeadMenu.addItem(BrightLeadCubicPowerMenuItem);
        let BrightLeadELPvsELOMenuItem = NSMenuItem(title: "ELP vs ELO", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        BrightLeadELPvsELOMenuItem.tag = 36
        BrightLeadELPvsELOMenuItem.target = self
        BrightLeadMenu.addItem(BrightLeadELPvsELOMenuItem);
        let BrightLeadEnvelopeCheckMenuItem = NSMenuItem(title: "Envelope Check", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        BrightLeadEnvelopeCheckMenuItem.tag = 37
        BrightLeadEnvelopeCheckMenuItem.target = self
        BrightLeadMenu.addItem(BrightLeadEnvelopeCheckMenuItem);
        let BrightLeadEvolutionMenuItem = NSMenuItem(title: "Evolution", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        BrightLeadEvolutionMenuItem.tag = 38
        BrightLeadEvolutionMenuItem.target = self
        BrightLeadMenu.addItem(BrightLeadEvolutionMenuItem);
        let BrightLeadFaceball2000MenuItem = NSMenuItem(title: "Faceball 2000", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        BrightLeadFaceball2000MenuItem.tag = 39
        BrightLeadFaceball2000MenuItem.target = self
        BrightLeadMenu.addItem(BrightLeadFaceball2000MenuItem);
        let BrightLeadFreezerBurnMenuItem = NSMenuItem(title: "Freezer Burn", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        BrightLeadFreezerBurnMenuItem.tag = 40
        BrightLeadFreezerBurnMenuItem.target = self
        BrightLeadMenu.addItem(BrightLeadFreezerBurnMenuItem);
        let BrightLeadManheimChristmasMenuItem = NSMenuItem(title: "Manheim Christmas", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        BrightLeadManheimChristmasMenuItem.tag = 41
        BrightLeadManheimChristmasMenuItem.target = self
        BrightLeadMenu.addItem(BrightLeadManheimChristmasMenuItem);
        let BrightLeadMasterSwitchMenuItem = NSMenuItem(title: "Master Switch", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        BrightLeadMasterSwitchMenuItem.tag = 42
        BrightLeadMasterSwitchMenuItem.target = self
        BrightLeadMenu.addItem(BrightLeadMasterSwitchMenuItem);
        let BrightLeadMildFMMenuItem = NSMenuItem(title: "Mild FM", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        BrightLeadMildFMMenuItem.tag = 43
        BrightLeadMildFMMenuItem.target = self
        BrightLeadMenu.addItem(BrightLeadMildFMMenuItem);
        let BrightLeadModernJazzMenuItem = NSMenuItem(title: "Modern Jazz", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        BrightLeadModernJazzMenuItem.tag = 44
        BrightLeadModernJazzMenuItem.target = self
        BrightLeadMenu.addItem(BrightLeadModernJazzMenuItem);
        let BrightLeadNoisetoSignalMenuItem = NSMenuItem(title: "Noise to Signal", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        BrightLeadNoisetoSignalMenuItem.tag = 45
        BrightLeadNoisetoSignalMenuItem.target = self
        BrightLeadMenu.addItem(BrightLeadNoisetoSignalMenuItem);
        let BrightLeadOctavizedMenuItem = NSMenuItem(title: "Octavized", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        BrightLeadOctavizedMenuItem.tag = 46
        BrightLeadOctavizedMenuItem.target = self
        BrightLeadMenu.addItem(BrightLeadOctavizedMenuItem);
        let BrightLeadOldSchoolMenuItem = NSMenuItem(title: "Old School", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        BrightLeadOldSchoolMenuItem.tag = 47
        BrightLeadOldSchoolMenuItem.target = self
        BrightLeadMenu.addItem(BrightLeadOldSchoolMenuItem);
        let BrightLeadPatchChordMenuItem = NSMenuItem(title: "Patch Chord", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        BrightLeadPatchChordMenuItem.tag = 48
        BrightLeadPatchChordMenuItem.target = self
        BrightLeadMenu.addItem(BrightLeadPatchChordMenuItem);
        let BrightLeadProgPianoMenuItem = NSMenuItem(title: "Prog Piano", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        BrightLeadProgPianoMenuItem.tag = 49
        BrightLeadProgPianoMenuItem.target = self
        BrightLeadMenu.addItem(BrightLeadProgPianoMenuItem);
        let BrightLeadResonantFourthsMenuItem = NSMenuItem(title: "Resonant Fourths", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        BrightLeadResonantFourthsMenuItem.tag = 50
        BrightLeadResonantFourthsMenuItem.target = self
        BrightLeadMenu.addItem(BrightLeadResonantFourthsMenuItem);
        let BrightLeadRhythmicFilterMenuItem = NSMenuItem(title: "Rhythmic Filter", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        BrightLeadRhythmicFilterMenuItem.tag = 51
        BrightLeadRhythmicFilterMenuItem.target = self
        BrightLeadMenu.addItem(BrightLeadRhythmicFilterMenuItem);
        let BrightLeadRhythmicWaveMenuItem = NSMenuItem(title: "Rhythmic Wave", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        BrightLeadRhythmicWaveMenuItem.tag = 52
        BrightLeadRhythmicWaveMenuItem.target = self
        BrightLeadMenu.addItem(BrightLeadRhythmicWaveMenuItem);
        let BrightLeadRockOperaMenuItem = NSMenuItem(title: "Rock Opera", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        BrightLeadRockOperaMenuItem.tag = 53
        BrightLeadRockOperaMenuItem.target = self
        BrightLeadMenu.addItem(BrightLeadRockOperaMenuItem);
        let BrightLeadShakenBakeMenuItem = NSMenuItem(title: "Shake n Bake", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        BrightLeadShakenBakeMenuItem.tag = 54
        BrightLeadShakenBakeMenuItem.target = self
        BrightLeadMenu.addItem(BrightLeadShakenBakeMenuItem);
        let BrightLeadSnarkyMenuItem = NSMenuItem(title: "Snarky", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        BrightLeadSnarkyMenuItem.tag = 55
        BrightLeadSnarkyMenuItem.target = self
        BrightLeadMenu.addItem(BrightLeadSnarkyMenuItem);
        let BrightLeadSpaceLeadMenuItem = NSMenuItem(title: "Space Lead", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        BrightLeadSpaceLeadMenuItem.tag = 56
        BrightLeadSpaceLeadMenuItem.target = self
        BrightLeadMenu.addItem(BrightLeadSpaceLeadMenuItem);
        let BrightLeadSquelchMenuItem = NSMenuItem(title: "Squelch", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        BrightLeadSquelchMenuItem.tag = 57
        BrightLeadSquelchMenuItem.target = self
        BrightLeadMenu.addItem(BrightLeadSquelchMenuItem);
        let BrightLeadSuperSawMenuItem = NSMenuItem(title: "Super Saw", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        BrightLeadSuperSawMenuItem.tag = 58
        BrightLeadSuperSawMenuItem.target = self
        BrightLeadMenu.addItem(BrightLeadSuperSawMenuItem);
        let BrightLeadSyncSummonedMenuItem = NSMenuItem(title: "Sync Summoned", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        BrightLeadSyncSummonedMenuItem.tag = 59
        BrightLeadSyncSummonedMenuItem.target = self
        BrightLeadMenu.addItem(BrightLeadSyncSummonedMenuItem);
        let BrightLeadTakeFiveMenuItem = NSMenuItem(title: "Take Five", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        BrightLeadTakeFiveMenuItem.tag = 60
        BrightLeadTakeFiveMenuItem.target = self
        BrightLeadMenu.addItem(BrightLeadTakeFiveMenuItem);
        let BrightLeadThreeSquareMenuItem = NSMenuItem(title: "Three Square", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        BrightLeadThreeSquareMenuItem.tag = 61
        BrightLeadThreeSquareMenuItem.target = self
        BrightLeadMenu.addItem(BrightLeadThreeSquareMenuItem);
        let BrightLeadTromboneMenuItem = NSMenuItem(title: "Trombone", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        BrightLeadTromboneMenuItem.tag = 62
        BrightLeadTromboneMenuItem.target = self
        BrightLeadMenu.addItem(BrightLeadTromboneMenuItem);
        let BrightLeadUltralightMenuItem = NSMenuItem(title: "Ultralight", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        BrightLeadUltralightMenuItem.tag = 63
        BrightLeadUltralightMenuItem.target = self
        BrightLeadMenu.addItem(BrightLeadUltralightMenuItem);
        let BrightLeadWaveShaperMenuItem = NSMenuItem(title: "Wave Shaper", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        BrightLeadWaveShaperMenuItem.tag = 64
        BrightLeadWaveShaperMenuItem.target = self
        BrightLeadMenu.addItem(BrightLeadWaveShaperMenuItem);
        let BrightLeadWhizKidMenuItem = NSMenuItem(title: "Whiz Kid", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        BrightLeadWhizKidMenuItem.tag = 65
        BrightLeadWhizKidMenuItem.target = self
        BrightLeadMenu.addItem(BrightLeadWhizKidMenuItem);
        let BrightLeadWideOpenMenuItem = NSMenuItem(title: "Wide Open", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        BrightLeadWideOpenMenuItem.tag = 66
        BrightLeadWideOpenMenuItem.target = self
        BrightLeadMenu.addItem(BrightLeadWideOpenMenuItem);

        let ElectroBassbyeXodeMenuItem = NSMenuItem(title: "Electro Bass by eXode", action: nil, keyEquivalent: "")
        ElectroBassbyeXodeMenuItem.tag = 0
        ElectroBassbyeXodeMenuItem.target = self
        menu.addItem(ElectroBassbyeXodeMenuItem)
        let ElectroBassbyeXodeMenu = NSMenu(title: "Electro Bass by eXode")
        menu.setSubmenu(ElectroBassbyeXodeMenu, for:ElectroBassbyeXodeMenuItem)

        let ElectroBassbyeXodeAmericanoEXMenuItem = NSMenuItem(title: "Americano EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        ElectroBassbyeXodeAmericanoEXMenuItem.tag = 67
        ElectroBassbyeXodeAmericanoEXMenuItem.target = self
        ElectroBassbyeXodeMenu.addItem(ElectroBassbyeXodeAmericanoEXMenuItem);
        let ElectroBassbyeXodeArmadilloEXMenuItem = NSMenuItem(title: "Armadillo EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        ElectroBassbyeXodeArmadilloEXMenuItem.tag = 68
        ElectroBassbyeXodeArmadilloEXMenuItem.target = self
        ElectroBassbyeXodeMenu.addItem(ElectroBassbyeXodeArmadilloEXMenuItem);
        let ElectroBassbyeXodeAttitudeBassEXMenuItem = NSMenuItem(title: "Attitude Bass EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        ElectroBassbyeXodeAttitudeBassEXMenuItem.tag = 69
        ElectroBassbyeXodeAttitudeBassEXMenuItem.target = self
        ElectroBassbyeXodeMenu.addItem(ElectroBassbyeXodeAttitudeBassEXMenuItem);
        let ElectroBassbyeXodeBakingBassEXMenuItem = NSMenuItem(title: "Baking Bass EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        ElectroBassbyeXodeBakingBassEXMenuItem.tag = 70
        ElectroBassbyeXodeBakingBassEXMenuItem.target = self
        ElectroBassbyeXodeMenu.addItem(ElectroBassbyeXodeBakingBassEXMenuItem);
        let ElectroBassbyeXodeBarberPoleEXMenuItem = NSMenuItem(title: "Barber Pole EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        ElectroBassbyeXodeBarberPoleEXMenuItem.tag = 71
        ElectroBassbyeXodeBarberPoleEXMenuItem.target = self
        ElectroBassbyeXodeMenu.addItem(ElectroBassbyeXodeBarberPoleEXMenuItem);
        let ElectroBassbyeXodeBigBossEXMenuItem = NSMenuItem(title: "Big Boss EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        ElectroBassbyeXodeBigBossEXMenuItem.tag = 72
        ElectroBassbyeXodeBigBossEXMenuItem.target = self
        ElectroBassbyeXodeMenu.addItem(ElectroBassbyeXodeBigBossEXMenuItem);
        let ElectroBassbyeXodeBiggerBadderEXMenuItem = NSMenuItem(title: "Bigger Badder EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        ElectroBassbyeXodeBiggerBadderEXMenuItem.tag = 73
        ElectroBassbyeXodeBiggerBadderEXMenuItem.target = self
        ElectroBassbyeXodeMenu.addItem(ElectroBassbyeXodeBiggerBadderEXMenuItem);
        let ElectroBassbyeXodeBossyMajorEXMenuItem = NSMenuItem(title: "Bossy Major EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        ElectroBassbyeXodeBossyMajorEXMenuItem.tag = 74
        ElectroBassbyeXodeBossyMajorEXMenuItem.target = self
        ElectroBassbyeXodeMenu.addItem(ElectroBassbyeXodeBossyMajorEXMenuItem);
        let ElectroBassbyeXodeButterBassEXMenuItem = NSMenuItem(title: "Butter Bass EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        ElectroBassbyeXodeButterBassEXMenuItem.tag = 75
        ElectroBassbyeXodeButterBassEXMenuItem.target = self
        ElectroBassbyeXodeMenu.addItem(ElectroBassbyeXodeButterBassEXMenuItem);
        let ElectroBassbyeXodeCMOSEXMenuItem = NSMenuItem(title: "CMOS EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        ElectroBassbyeXodeCMOSEXMenuItem.tag = 76
        ElectroBassbyeXodeCMOSEXMenuItem.target = self
        ElectroBassbyeXodeMenu.addItem(ElectroBassbyeXodeCMOSEXMenuItem);
        let ElectroBassbyeXodeChipperEXMenuItem = NSMenuItem(title: "Chipper EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        ElectroBassbyeXodeChipperEXMenuItem.tag = 77
        ElectroBassbyeXodeChipperEXMenuItem.target = self
        ElectroBassbyeXodeMenu.addItem(ElectroBassbyeXodeChipperEXMenuItem);
        let ElectroBassbyeXodeClassicRezEXMenuItem = NSMenuItem(title: "Classic Rez EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        ElectroBassbyeXodeClassicRezEXMenuItem.tag = 78
        ElectroBassbyeXodeClassicRezEXMenuItem.target = self
        ElectroBassbyeXodeMenu.addItem(ElectroBassbyeXodeClassicRezEXMenuItem);
        let ElectroBassbyeXodeCruelSquarerEXMenuItem = NSMenuItem(title: "Cruel Squarer EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        ElectroBassbyeXodeCruelSquarerEXMenuItem.tag = 79
        ElectroBassbyeXodeCruelSquarerEXMenuItem.target = self
        ElectroBassbyeXodeMenu.addItem(ElectroBassbyeXodeCruelSquarerEXMenuItem);
        let ElectroBassbyeXodeDampedSquareEXMenuItem = NSMenuItem(title: "Damped Square EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        ElectroBassbyeXodeDampedSquareEXMenuItem.tag = 80
        ElectroBassbyeXodeDampedSquareEXMenuItem.target = self
        ElectroBassbyeXodeMenu.addItem(ElectroBassbyeXodeDampedSquareEXMenuItem);
        let ElectroBassbyeXodeDataPacketEXMenuItem = NSMenuItem(title: "Data Packet EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        ElectroBassbyeXodeDataPacketEXMenuItem.tag = 81
        ElectroBassbyeXodeDataPacketEXMenuItem.target = self
        ElectroBassbyeXodeMenu.addItem(ElectroBassbyeXodeDataPacketEXMenuItem);
        let ElectroBassbyeXodeDetroitMinorEXMenuItem = NSMenuItem(title: "Detroit Minor EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        ElectroBassbyeXodeDetroitMinorEXMenuItem.tag = 82
        ElectroBassbyeXodeDetroitMinorEXMenuItem.target = self
        ElectroBassbyeXodeMenu.addItem(ElectroBassbyeXodeDetroitMinorEXMenuItem);
        let ElectroBassbyeXodeDialInEXMenuItem = NSMenuItem(title: "Dial In EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        ElectroBassbyeXodeDialInEXMenuItem.tag = 83
        ElectroBassbyeXodeDialInEXMenuItem.target = self
        ElectroBassbyeXodeMenu.addItem(ElectroBassbyeXodeDialInEXMenuItem);
        let ElectroBassbyeXodeDontTellEXMenuItem = NSMenuItem(title: "Don't Tell EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        ElectroBassbyeXodeDontTellEXMenuItem.tag = 84
        ElectroBassbyeXodeDontTellEXMenuItem.target = self
        ElectroBassbyeXodeMenu.addItem(ElectroBassbyeXodeDontTellEXMenuItem);
        let ElectroBassbyeXodeElectroSawEXMenuItem = NSMenuItem(title: "Electro Saw EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        ElectroBassbyeXodeElectroSawEXMenuItem.tag = 85
        ElectroBassbyeXodeElectroSawEXMenuItem.target = self
        ElectroBassbyeXodeMenu.addItem(ElectroBassbyeXodeElectroSawEXMenuItem);
        let ElectroBassbyeXodeErrorCodeEXMenuItem = NSMenuItem(title: "Error Code EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        ElectroBassbyeXodeErrorCodeEXMenuItem.tag = 86
        ElectroBassbyeXodeErrorCodeEXMenuItem.target = self
        ElectroBassbyeXodeMenu.addItem(ElectroBassbyeXodeErrorCodeEXMenuItem);
        let ElectroBassbyeXodeFunkdBassEXMenuItem = NSMenuItem(title: "Funkd Bass EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        ElectroBassbyeXodeFunkdBassEXMenuItem.tag = 87
        ElectroBassbyeXodeFunkdBassEXMenuItem.target = self
        ElectroBassbyeXodeMenu.addItem(ElectroBassbyeXodeFunkdBassEXMenuItem);
        let ElectroBassbyeXodeGhastlyBassEXMenuItem = NSMenuItem(title: "Ghastly Bass EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        ElectroBassbyeXodeGhastlyBassEXMenuItem.tag = 88
        ElectroBassbyeXodeGhastlyBassEXMenuItem.target = self
        ElectroBassbyeXodeMenu.addItem(ElectroBassbyeXodeGhastlyBassEXMenuItem);
        let ElectroBassbyeXodeGoFourthEXMenuItem = NSMenuItem(title: "Go Fourth EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        ElectroBassbyeXodeGoFourthEXMenuItem.tag = 89
        ElectroBassbyeXodeGoFourthEXMenuItem.target = self
        ElectroBassbyeXodeMenu.addItem(ElectroBassbyeXodeGoFourthEXMenuItem);
        let ElectroBassbyeXodeHauserEXMenuItem = NSMenuItem(title: "Hauser EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        ElectroBassbyeXodeHauserEXMenuItem.tag = 90
        ElectroBassbyeXodeHauserEXMenuItem.target = self
        ElectroBassbyeXodeMenu.addItem(ElectroBassbyeXodeHauserEXMenuItem);
        let ElectroBassbyeXodeImagineEXMenuItem = NSMenuItem(title: "Imagine EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        ElectroBassbyeXodeImagineEXMenuItem.tag = 91
        ElectroBassbyeXodeImagineEXMenuItem.target = self
        ElectroBassbyeXodeMenu.addItem(ElectroBassbyeXodeImagineEXMenuItem);
        let ElectroBassbyeXodeKeenBassEXMenuItem = NSMenuItem(title: "Keen Bass EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        ElectroBassbyeXodeKeenBassEXMenuItem.tag = 92
        ElectroBassbyeXodeKeenBassEXMenuItem.target = self
        ElectroBassbyeXodeMenu.addItem(ElectroBassbyeXodeKeenBassEXMenuItem);
        let ElectroBassbyeXodeLectroEXMenuItem = NSMenuItem(title: "Lectro EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        ElectroBassbyeXodeLectroEXMenuItem.tag = 93
        ElectroBassbyeXodeLectroEXMenuItem.target = self
        ElectroBassbyeXodeMenu.addItem(ElectroBassbyeXodeLectroEXMenuItem);
        let ElectroBassbyeXodeLushBassEXMenuItem = NSMenuItem(title: "Lush Bass EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        ElectroBassbyeXodeLushBassEXMenuItem.tag = 94
        ElectroBassbyeXodeLushBassEXMenuItem.target = self
        ElectroBassbyeXodeMenu.addItem(ElectroBassbyeXodeLushBassEXMenuItem);
        let ElectroBassbyeXodeMellowBassEXMenuItem = NSMenuItem(title: "Mellow Bass EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        ElectroBassbyeXodeMellowBassEXMenuItem.tag = 95
        ElectroBassbyeXodeMellowBassEXMenuItem.target = self
        ElectroBassbyeXodeMenu.addItem(ElectroBassbyeXodeMellowBassEXMenuItem);
        let ElectroBassbyeXodeMetaSquareEXMenuItem = NSMenuItem(title: "Meta Square EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        ElectroBassbyeXodeMetaSquareEXMenuItem.tag = 96
        ElectroBassbyeXodeMetaSquareEXMenuItem.target = self
        ElectroBassbyeXodeMenu.addItem(ElectroBassbyeXodeMetaSquareEXMenuItem);
        let ElectroBassbyeXodeMotoBassEXMenuItem = NSMenuItem(title: "Moto Bass EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        ElectroBassbyeXodeMotoBassEXMenuItem.tag = 97
        ElectroBassbyeXodeMotoBassEXMenuItem.target = self
        ElectroBassbyeXodeMenu.addItem(ElectroBassbyeXodeMotoBassEXMenuItem);
        let ElectroBassbyeXodeNewSchoolEXMenuItem = NSMenuItem(title: "New School EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        ElectroBassbyeXodeNewSchoolEXMenuItem.tag = 98
        ElectroBassbyeXodeNewSchoolEXMenuItem.target = self
        ElectroBassbyeXodeMenu.addItem(ElectroBassbyeXodeNewSchoolEXMenuItem);
        let ElectroBassbyeXodeNightmareEXMenuItem = NSMenuItem(title: "Nightmare EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        ElectroBassbyeXodeNightmareEXMenuItem.tag = 99
        ElectroBassbyeXodeNightmareEXMenuItem.target = self
        ElectroBassbyeXodeMenu.addItem(ElectroBassbyeXodeNightmareEXMenuItem);
        let ElectroBassbyeXodePOWBassEXMenuItem = NSMenuItem(title: "POW Bass EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        ElectroBassbyeXodePOWBassEXMenuItem.tag = 100
        ElectroBassbyeXodePOWBassEXMenuItem.target = self
        ElectroBassbyeXodeMenu.addItem(ElectroBassbyeXodePOWBassEXMenuItem);
        let ElectroBassbyeXodeQuackerEXMenuItem = NSMenuItem(title: "Quacker EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        ElectroBassbyeXodeQuackerEXMenuItem.tag = 101
        ElectroBassbyeXodeQuackerEXMenuItem.target = self
        ElectroBassbyeXodeMenu.addItem(ElectroBassbyeXodeQuackerEXMenuItem);
        let ElectroBassbyeXodeRubberyEXMenuItem = NSMenuItem(title: "Rubbery EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        ElectroBassbyeXodeRubberyEXMenuItem.tag = 102
        ElectroBassbyeXodeRubberyEXMenuItem.target = self
        ElectroBassbyeXodeMenu.addItem(ElectroBassbyeXodeRubberyEXMenuItem);
        let ElectroBassbyeXodeSawAlertEXMenuItem = NSMenuItem(title: "Saw Alert EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        ElectroBassbyeXodeSawAlertEXMenuItem.tag = 103
        ElectroBassbyeXodeSawAlertEXMenuItem.target = self
        ElectroBassbyeXodeMenu.addItem(ElectroBassbyeXodeSawAlertEXMenuItem);
        let ElectroBassbyeXodeSawyBassEXMenuItem = NSMenuItem(title: "Sawy Bass EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        ElectroBassbyeXodeSawyBassEXMenuItem.tag = 104
        ElectroBassbyeXodeSawyBassEXMenuItem.target = self
        ElectroBassbyeXodeMenu.addItem(ElectroBassbyeXodeSawyBassEXMenuItem);
        let ElectroBassbyeXodeSquaringBassEXMenuItem = NSMenuItem(title: "Squaring Bass EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        ElectroBassbyeXodeSquaringBassEXMenuItem.tag = 105
        ElectroBassbyeXodeSquaringBassEXMenuItem.target = self
        ElectroBassbyeXodeMenu.addItem(ElectroBassbyeXodeSquaringBassEXMenuItem);
        let ElectroBassbyeXodeStringentEXMenuItem = NSMenuItem(title: "Stringent EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        ElectroBassbyeXodeStringentEXMenuItem.tag = 106
        ElectroBassbyeXodeStringentEXMenuItem.target = self
        ElectroBassbyeXodeMenu.addItem(ElectroBassbyeXodeStringentEXMenuItem);
        let ElectroBassbyeXodeTalkerEXMenuItem = NSMenuItem(title: "Talker EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        ElectroBassbyeXodeTalkerEXMenuItem.tag = 107
        ElectroBassbyeXodeTalkerEXMenuItem.target = self
        ElectroBassbyeXodeMenu.addItem(ElectroBassbyeXodeTalkerEXMenuItem);
        let ElectroBassbyeXodeTheFoundationEXMenuItem = NSMenuItem(title: "The Foundation EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        ElectroBassbyeXodeTheFoundationEXMenuItem.tag = 108
        ElectroBassbyeXodeTheFoundationEXMenuItem.target = self
        ElectroBassbyeXodeMenu.addItem(ElectroBassbyeXodeTheFoundationEXMenuItem);
        let ElectroBassbyeXodeToadstoolEXMenuItem = NSMenuItem(title: "Toadstool EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        ElectroBassbyeXodeToadstoolEXMenuItem.tag = 109
        ElectroBassbyeXodeToadstoolEXMenuItem.target = self
        ElectroBassbyeXodeMenu.addItem(ElectroBassbyeXodeToadstoolEXMenuItem);
        let ElectroBassbyeXodeTomCatEXMenuItem = NSMenuItem(title: "Tom Cat EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        ElectroBassbyeXodeTomCatEXMenuItem.tag = 110
        ElectroBassbyeXodeTomCatEXMenuItem.target = self
        ElectroBassbyeXodeMenu.addItem(ElectroBassbyeXodeTomCatEXMenuItem);
        let ElectroBassbyeXodeTrinityEXMenuItem = NSMenuItem(title: "Trinity EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        ElectroBassbyeXodeTrinityEXMenuItem.tag = 111
        ElectroBassbyeXodeTrinityEXMenuItem.target = self
        ElectroBassbyeXodeMenu.addItem(ElectroBassbyeXodeTrinityEXMenuItem);
        let ElectroBassbyeXodeUltranEXMenuItem = NSMenuItem(title: "Ultran EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        ElectroBassbyeXodeUltranEXMenuItem.tag = 112
        ElectroBassbyeXodeUltranEXMenuItem.target = self
        ElectroBassbyeXodeMenu.addItem(ElectroBassbyeXodeUltranEXMenuItem);
        let ElectroBassbyeXodeUpsetBassEXMenuItem = NSMenuItem(title: "Upset Bass EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        ElectroBassbyeXodeUpsetBassEXMenuItem.tag = 113
        ElectroBassbyeXodeUpsetBassEXMenuItem.target = self
        ElectroBassbyeXodeMenu.addItem(ElectroBassbyeXodeUpsetBassEXMenuItem);
        let ElectroBassbyeXodeWhatIfEXMenuItem = NSMenuItem(title: "What If EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        ElectroBassbyeXodeWhatIfEXMenuItem.tag = 114
        ElectroBassbyeXodeWhatIfEXMenuItem.target = self
        ElectroBassbyeXodeMenu.addItem(ElectroBassbyeXodeWhatIfEXMenuItem);
        let ElectroBassbyeXodeWubWubBassEXMenuItem = NSMenuItem(title: "Wub Wub Bass EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        ElectroBassbyeXodeWubWubBassEXMenuItem.tag = 115
        ElectroBassbyeXodeWubWubBassEXMenuItem.target = self
        ElectroBassbyeXodeMenu.addItem(ElectroBassbyeXodeWubWubBassEXMenuItem);
        let ElectroBassbyeXodeYetAnotherHouseEXMenuItem = NSMenuItem(title: "Yet Another House EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        ElectroBassbyeXodeYetAnotherHouseEXMenuItem.tag = 116
        ElectroBassbyeXodeYetAnotherHouseEXMenuItem.target = self
        ElectroBassbyeXodeMenu.addItem(ElectroBassbyeXodeYetAnotherHouseEXMenuItem);

        let FXMenuItem = NSMenuItem(title: "FX", action: nil, keyEquivalent: "")
        FXMenuItem.tag = 0
        FXMenuItem.target = self
        menu.addItem(FXMenuItem)
        let FXMenu = NSMenu(title: "FX")
        menu.setSubmenu(FXMenu, for:FXMenuItem)

        let FXBlastMenuItem = NSMenuItem(title: "Blast", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        FXBlastMenuItem.tag = 117
        FXBlastMenuItem.target = self
        FXMenu.addItem(FXBlastMenuItem);
        let FXBrokenDrumMenuItem = NSMenuItem(title: "Broken Drum", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        FXBrokenDrumMenuItem.tag = 118
        FXBrokenDrumMenuItem.target = self
        FXMenu.addItem(FXBrokenDrumMenuItem);
        let FXBrokenGongMenuItem = NSMenuItem(title: "Broken Gong", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        FXBrokenGongMenuItem.tag = 119
        FXBrokenGongMenuItem.target = self
        FXMenu.addItem(FXBrokenGongMenuItem);
        let FXDocumentaryMenuItem = NSMenuItem(title: "Documentary", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        FXDocumentaryMenuItem.tag = 120
        FXDocumentaryMenuItem.target = self
        FXMenu.addItem(FXDocumentaryMenuItem);
        let FXDropletsMenuItem = NSMenuItem(title: "Droplets", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        FXDropletsMenuItem.tag = 121
        FXDropletsMenuItem.target = self
        FXMenu.addItem(FXDropletsMenuItem);
        let FXFMFadeMenuItem = NSMenuItem(title: "FM Fade", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        FXFMFadeMenuItem.tag = 122
        FXFMFadeMenuItem.target = self
        FXMenu.addItem(FXFMFadeMenuItem);
        let FXFMRezMenuItem = NSMenuItem(title: "FM Rez", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        FXFMRezMenuItem.tag = 123
        FXFMRezMenuItem.target = self
        FXMenu.addItem(FXFMRezMenuItem);
        let FXFilterNoiseMenuItem = NSMenuItem(title: "Filter Noise", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        FXFilterNoiseMenuItem.tag = 124
        FXFilterNoiseMenuItem.target = self
        FXMenu.addItem(FXFilterNoiseMenuItem);
        let FXFutureJazzMenuItem = NSMenuItem(title: "Future Jazz", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        FXFutureJazzMenuItem.tag = 125
        FXFutureJazzMenuItem.target = self
        FXMenu.addItem(FXFutureJazzMenuItem);
        let FXHammerTimeMenuItem = NSMenuItem(title: "Hammer Time", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        FXHammerTimeMenuItem.tag = 126
        FXHammerTimeMenuItem.target = self
        FXMenu.addItem(FXHammerTimeMenuItem);
        let FXKickMenuItem = NSMenuItem(title: "Kick", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        FXKickMenuItem.tag = 127
        FXKickMenuItem.target = self
        FXMenu.addItem(FXKickMenuItem);
        let FXKnockerMenuItem = NSMenuItem(title: "Knocker", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        FXKnockerMenuItem.tag = 128
        FXKnockerMenuItem.target = self
        FXMenu.addItem(FXKnockerMenuItem);
        let FXRhythmicChordMenuItem = NSMenuItem(title: "Rhythmic Chord", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        FXRhythmicChordMenuItem.tag = 129
        FXRhythmicChordMenuItem.target = self
        FXMenu.addItem(FXRhythmicChordMenuItem);
        let FXSlowFadeMenuItem = NSMenuItem(title: "Slow Fade", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        FXSlowFadeMenuItem.tag = 130
        FXSlowFadeMenuItem.target = self
        FXMenu.addItem(FXSlowFadeMenuItem);
        let FXSlowlyDyingMenuItem = NSMenuItem(title: "Slowly Dying", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        FXSlowlyDyingMenuItem.tag = 131
        FXSlowlyDyingMenuItem.target = self
        FXMenu.addItem(FXSlowlyDyingMenuItem);
        let FXTHX1337MenuItem = NSMenuItem(title: "THX 1337", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        FXTHX1337MenuItem.tag = 132
        FXTHX1337MenuItem.target = self
        FXMenu.addItem(FXTHX1337MenuItem);
        let FXWaveMenuItem = NSMenuItem(title: "Wave", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        FXWaveMenuItem.tag = 133
        FXWaveMenuItem.target = self
        FXMenu.addItem(FXWaveMenuItem);

        let PercLeadMenuItem = NSMenuItem(title: "Perc Lead", action: nil, keyEquivalent: "")
        PercLeadMenuItem.tag = 0
        PercLeadMenuItem.target = self
        menu.addItem(PercLeadMenuItem)
        let PercLeadMenu = NSMenu(title: "Perc Lead")
        menu.setSubmenu(PercLeadMenu, for:PercLeadMenuItem)

        let PercLead80sHitMenuItem = NSMenuItem(title: "80s Hit", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        PercLead80sHitMenuItem.tag = 134
        PercLead80sHitMenuItem.target = self
        PercLeadMenu.addItem(PercLead80sHitMenuItem);
        let PercLeadB4MenuItem = NSMenuItem(title: "B4", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        PercLeadB4MenuItem.tag = 135
        PercLeadB4MenuItem.target = self
        PercLeadMenu.addItem(PercLeadB4MenuItem);
        let PercLeadCheeseballMenuItem = NSMenuItem(title: "Cheeseball", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        PercLeadCheeseballMenuItem.tag = 136
        PercLeadCheeseballMenuItem.target = self
        PercLeadMenu.addItem(PercLeadCheeseballMenuItem);
        let PercLeadCubicRezMenuItem = NSMenuItem(title: "Cubic Rez", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        PercLeadCubicRezMenuItem.tag = 137
        PercLeadCubicRezMenuItem.target = self
        PercLeadMenu.addItem(PercLeadCubicRezMenuItem);
        let PercLeadMonoclavMenuItem = NSMenuItem(title: "Monoclav", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        PercLeadMonoclavMenuItem.tag = 138
        PercLeadMonoclavMenuItem.target = self
        PercLeadMenu.addItem(PercLeadMonoclavMenuItem);
        let PercLeadNeonMenuItem = NSMenuItem(title: "Neon", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        PercLeadNeonMenuItem.tag = 139
        PercLeadNeonMenuItem.target = self
        PercLeadMenu.addItem(PercLeadNeonMenuItem);
        let PercLeadNoseyMenuItem = NSMenuItem(title: "Nosey", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        PercLeadNoseyMenuItem.tag = 140
        PercLeadNoseyMenuItem.target = self
        PercLeadMenu.addItem(PercLeadNoseyMenuItem);
        let PercLeadOriginalHipMenuItem = NSMenuItem(title: "Original Hip", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        PercLeadOriginalHipMenuItem.tag = 141
        PercLeadOriginalHipMenuItem.target = self
        PercLeadMenu.addItem(PercLeadOriginalHipMenuItem);
        let PercLeadPanningBellsMenuItem = NSMenuItem(title: "Panning Bells", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        PercLeadPanningBellsMenuItem.tag = 142
        PercLeadPanningBellsMenuItem.target = self
        PercLeadMenu.addItem(PercLeadPanningBellsMenuItem);
        let PercLeadPizzacatoMenuItem = NSMenuItem(title: "Pizzacato", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        PercLeadPizzacatoMenuItem.tag = 143
        PercLeadPizzacatoMenuItem.target = self
        PercLeadMenu.addItem(PercLeadPizzacatoMenuItem);
        let PercLeadPluckedGlassMenuItem = NSMenuItem(title: "Plucked Glass", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        PercLeadPluckedGlassMenuItem.tag = 144
        PercLeadPluckedGlassMenuItem.target = self
        PercLeadMenu.addItem(PercLeadPluckedGlassMenuItem);
        let PercLeadPluckedTrianglesMenuItem = NSMenuItem(title: "Plucked Triangles", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        PercLeadPluckedTrianglesMenuItem.tag = 145
        PercLeadPluckedTrianglesMenuItem.target = self
        PercLeadMenu.addItem(PercLeadPluckedTrianglesMenuItem);
        let PercLeadRedonkulousRezMenuItem = NSMenuItem(title: "Redonkulous Rez", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        PercLeadRedonkulousRezMenuItem.tag = 146
        PercLeadRedonkulousRezMenuItem.target = self
        PercLeadMenu.addItem(PercLeadRedonkulousRezMenuItem);
        let PercLeadRezAttackMenuItem = NSMenuItem(title: "Rez Attack", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        PercLeadRezAttackMenuItem.tag = 147
        PercLeadRezAttackMenuItem.target = self
        PercLeadMenu.addItem(PercLeadRezAttackMenuItem);
        let PercLeadSlowFilterMenuItem = NSMenuItem(title: "Slow Filter", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        PercLeadSlowFilterMenuItem.tag = 148
        PercLeadSlowFilterMenuItem.target = self
        PercLeadMenu.addItem(PercLeadSlowFilterMenuItem);
        let PercLeadStopWatchMenuItem = NSMenuItem(title: "Stop Watch", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        PercLeadStopWatchMenuItem.tag = 149
        PercLeadStopWatchMenuItem.target = self
        PercLeadMenu.addItem(PercLeadStopWatchMenuItem);
        let PercLeadThumbPianoMenuItem = NSMenuItem(title: "Thumb Piano", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        PercLeadThumbPianoMenuItem.tag = 150
        PercLeadThumbPianoMenuItem.target = self
        PercLeadMenu.addItem(PercLeadThumbPianoMenuItem);
        let PercLeadVelocityRezMenuItem = NSMenuItem(title: "Velocity Rez", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        PercLeadVelocityRezMenuItem.tag = 151
        PercLeadVelocityRezMenuItem.target = self
        PercLeadMenu.addItem(PercLeadVelocityRezMenuItem);

        let SoftLeadMenuItem = NSMenuItem(title: "Soft Lead", action: nil, keyEquivalent: "")
        SoftLeadMenuItem.tag = 0
        SoftLeadMenuItem.target = self
        menu.addItem(SoftLeadMenuItem)
        let SoftLeadMenu = NSMenu(title: "Soft Lead")
        menu.setSubmenu(SoftLeadMenu, for:SoftLeadMenuItem)

        let SoftLeadAcidJazzMenuItem = NSMenuItem(title: "Acid Jazz", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SoftLeadAcidJazzMenuItem.tag = 152
        SoftLeadAcidJazzMenuItem.target = self
        SoftLeadMenu.addItem(SoftLeadAcidJazzMenuItem);
        let SoftLeadChickFiletMenuItem = NSMenuItem(title: "Chick Filet", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SoftLeadChickFiletMenuItem.tag = 153
        SoftLeadChickFiletMenuItem.target = self
        SoftLeadMenu.addItem(SoftLeadChickFiletMenuItem);
        let SoftLeadDetuneSweepMenuItem = NSMenuItem(title: "Detune Sweep", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SoftLeadDetuneSweepMenuItem.tag = 154
        SoftLeadDetuneSweepMenuItem.target = self
        SoftLeadMenu.addItem(SoftLeadDetuneSweepMenuItem);
        let SoftLeadEducationalTVMenuItem = NSMenuItem(title: "Educational TV", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SoftLeadEducationalTVMenuItem.tag = 155
        SoftLeadEducationalTVMenuItem.target = self
        SoftLeadMenu.addItem(SoftLeadEducationalTVMenuItem);
        let SoftLeadEitherMenuItem = NSMenuItem(title: "Either", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SoftLeadEitherMenuItem.tag = 156
        SoftLeadEitherMenuItem.target = self
        SoftLeadMenu.addItem(SoftLeadEitherMenuItem);
        let SoftLeadEnglishHornMenuItem = NSMenuItem(title: "English Horn", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SoftLeadEnglishHornMenuItem.tag = 157
        SoftLeadEnglishHornMenuItem.target = self
        SoftLeadMenu.addItem(SoftLeadEnglishHornMenuItem);
        let SoftLeadHalfTheManMenuItem = NSMenuItem(title: "Half The Man", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SoftLeadHalfTheManMenuItem.tag = 158
        SoftLeadHalfTheManMenuItem.target = self
        SoftLeadMenu.addItem(SoftLeadHalfTheManMenuItem);
        let SoftLeadHighFivesMenuItem = NSMenuItem(title: "High Fives", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SoftLeadHighFivesMenuItem.tag = 159
        SoftLeadHighFivesMenuItem.target = self
        SoftLeadMenu.addItem(SoftLeadHighFivesMenuItem);
        let SoftLeadHighFoursMenuItem = NSMenuItem(title: "High Fours", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SoftLeadHighFoursMenuItem.tag = 160
        SoftLeadHighFoursMenuItem.target = self
        SoftLeadMenu.addItem(SoftLeadHighFoursMenuItem);
        let SoftLeadLazySundayMenuItem = NSMenuItem(title: "Lazy Sunday", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SoftLeadLazySundayMenuItem.tag = 161
        SoftLeadLazySundayMenuItem.target = self
        SoftLeadMenu.addItem(SoftLeadLazySundayMenuItem);
        let SoftLeadMellowJelloMenuItem = NSMenuItem(title: "Mellow Jello", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SoftLeadMellowJelloMenuItem.tag = 162
        SoftLeadMellowJelloMenuItem.target = self
        SoftLeadMenu.addItem(SoftLeadMellowJelloMenuItem);
        let SoftLeadSilkyMenuItem = NSMenuItem(title: "Silky", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SoftLeadSilkyMenuItem.tag = 163
        SoftLeadSilkyMenuItem.target = self
        SoftLeadMenu.addItem(SoftLeadSilkyMenuItem);
        let SoftLeadSimpleSyncMenuItem = NSMenuItem(title: "Simple Sync", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SoftLeadSimpleSyncMenuItem.tag = 164
        SoftLeadSimpleSyncMenuItem.target = self
        SoftLeadMenu.addItem(SoftLeadSimpleSyncMenuItem);
        let SoftLeadSingingModWheelMenuItem = NSMenuItem(title: "Singing Mod Wheel", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SoftLeadSingingModWheelMenuItem.tag = 165
        SoftLeadSingingModWheelMenuItem.target = self
        SoftLeadMenu.addItem(SoftLeadSingingModWheelMenuItem);
        let SoftLeadSingleServingMenuItem = NSMenuItem(title: "Single Serving", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SoftLeadSingleServingMenuItem.tag = 166
        SoftLeadSingleServingMenuItem.target = self
        SoftLeadMenu.addItem(SoftLeadSingleServingMenuItem);
        let SoftLeadSkinnyMenuItem = NSMenuItem(title: "Skinny", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SoftLeadSkinnyMenuItem.tag = 167
        SoftLeadSkinnyMenuItem.target = self
        SoftLeadMenu.addItem(SoftLeadSkinnyMenuItem);
        let SoftLeadSlowSawMenuItem = NSMenuItem(title: "Slow Saw", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SoftLeadSlowSawMenuItem.tag = 168
        SoftLeadSlowSawMenuItem.target = self
        SoftLeadMenu.addItem(SoftLeadSlowSawMenuItem);
        let SoftLeadSmoothGlideMenuItem = NSMenuItem(title: "Smooth Glide", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SoftLeadSmoothGlideMenuItem.tag = 169
        SoftLeadSmoothGlideMenuItem.target = self
        SoftLeadMenu.addItem(SoftLeadSmoothGlideMenuItem);
        let SoftLeadSwitchedOnMenuItem = NSMenuItem(title: "Switched On", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SoftLeadSwitchedOnMenuItem.tag = 170
        SoftLeadSwitchedOnMenuItem.target = self
        SoftLeadMenu.addItem(SoftLeadSwitchedOnMenuItem);
        let SoftLeadSyncRezMenuItem = NSMenuItem(title: "Sync Rez", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SoftLeadSyncRezMenuItem.tag = 171
        SoftLeadSyncRezMenuItem.target = self
        SoftLeadMenu.addItem(SoftLeadSyncRezMenuItem);
        let SoftLeadTouchToneMenuItem = NSMenuItem(title: "Touch Tone", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SoftLeadTouchToneMenuItem.tag = 172
        SoftLeadTouchToneMenuItem.target = self
        SoftLeadMenu.addItem(SoftLeadTouchToneMenuItem);
        let SoftLeadTriToneMenuItem = NSMenuItem(title: "Tri Tone", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SoftLeadTriToneMenuItem.tag = 173
        SoftLeadTriToneMenuItem.target = self
        SoftLeadMenu.addItem(SoftLeadTriToneMenuItem);
        let SoftLeadTriangularMenuItem = NSMenuItem(title: "Triangular", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SoftLeadTriangularMenuItem.tag = 174
        SoftLeadTriangularMenuItem.target = self
        SoftLeadMenu.addItem(SoftLeadTriangularMenuItem);
        let SoftLeadTrickyMenuItem = NSMenuItem(title: "Tricky", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SoftLeadTrickyMenuItem.tag = 175
        SoftLeadTrickyMenuItem.target = self
        SoftLeadMenu.addItem(SoftLeadTrickyMenuItem);
        let SoftLeadUltrasmoothMenuItem = NSMenuItem(title: "Ultrasmooth", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SoftLeadUltrasmoothMenuItem.tag = 176
        SoftLeadUltrasmoothMenuItem.target = self
        SoftLeadMenu.addItem(SoftLeadUltrasmoothMenuItem);
        let SoftLeadVibratoThirdsMenuItem = NSMenuItem(title: "Vibrato Thirds", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SoftLeadVibratoThirdsMenuItem.tag = 177
        SoftLeadVibratoThirdsMenuItem.target = self
        SoftLeadMenu.addItem(SoftLeadVibratoThirdsMenuItem);
        let SoftLeadWindTunnelMenuItem = NSMenuItem(title: "Wind Tunnel", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SoftLeadWindTunnelMenuItem.tag = 178
        SoftLeadWindTunnelMenuItem.target = self
        SoftLeadMenu.addItem(SoftLeadWindTunnelMenuItem);

        let SynthwavebyeXodeMenuItem = NSMenuItem(title: "Synthwave by eXode", action: nil, keyEquivalent: "")
        SynthwavebyeXodeMenuItem.tag = 0
        SynthwavebyeXodeMenuItem.target = self
        menu.addItem(SynthwavebyeXodeMenuItem)
        let SynthwavebyeXodeMenu = NSMenu(title: "Synthwave by eXode")
        menu.setSubmenu(SynthwavebyeXodeMenu, for:SynthwavebyeXodeMenuItem)

        let SynthwavebyeXodeBACarpenterEXMenuItem = NSMenuItem(title: "BA Carpenter EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SynthwavebyeXodeBACarpenterEXMenuItem.tag = 179
        SynthwavebyeXodeBACarpenterEXMenuItem.target = self
        SynthwavebyeXodeMenu.addItem(SynthwavebyeXodeBACarpenterEXMenuItem);
        let SynthwavebyeXodeBADarkSustainEXMenuItem = NSMenuItem(title: "BA Dark Sustain EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SynthwavebyeXodeBADarkSustainEXMenuItem.tag = 180
        SynthwavebyeXodeBADarkSustainEXMenuItem.target = self
        SynthwavebyeXodeMenu.addItem(SynthwavebyeXodeBADarkSustainEXMenuItem);
        let SynthwavebyeXodeBADeepStabEXMenuItem = NSMenuItem(title: "BA Deep Stab EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SynthwavebyeXodeBADeepStabEXMenuItem.tag = 181
        SynthwavebyeXodeBADeepStabEXMenuItem.target = self
        SynthwavebyeXodeMenu.addItem(SynthwavebyeXodeBADeepStabEXMenuItem);
        let SynthwavebyeXodeBADivisionEXMenuItem = NSMenuItem(title: "BA Division EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SynthwavebyeXodeBADivisionEXMenuItem.tag = 182
        SynthwavebyeXodeBADivisionEXMenuItem.target = self
        SynthwavebyeXodeMenu.addItem(SynthwavebyeXodeBADivisionEXMenuItem);
        let SynthwavebyeXodeBAFoundersEXMenuItem = NSMenuItem(title: "BA Founders EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SynthwavebyeXodeBAFoundersEXMenuItem.tag = 183
        SynthwavebyeXodeBAFoundersEXMenuItem.target = self
        SynthwavebyeXodeMenu.addItem(SynthwavebyeXodeBAFoundersEXMenuItem);
        let SynthwavebyeXodeBAHardEXMenuItem = NSMenuItem(title: "BA Hard EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SynthwavebyeXodeBAHardEXMenuItem.tag = 184
        SynthwavebyeXodeBAHardEXMenuItem.target = self
        SynthwavebyeXodeMenu.addItem(SynthwavebyeXodeBAHardEXMenuItem);
        let SynthwavebyeXodeBAHarshEXMenuItem = NSMenuItem(title: "BA Harsh EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SynthwavebyeXodeBAHarshEXMenuItem.tag = 185
        SynthwavebyeXodeBAHarshEXMenuItem.target = self
        SynthwavebyeXodeMenu.addItem(SynthwavebyeXodeBAHarshEXMenuItem);
        let SynthwavebyeXodeBAHethSaleyEXMenuItem = NSMenuItem(title: "BA Heth Saley EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SynthwavebyeXodeBAHethSaleyEXMenuItem.tag = 186
        SynthwavebyeXodeBAHethSaleyEXMenuItem.target = self
        SynthwavebyeXodeMenu.addItem(SynthwavebyeXodeBAHethSaleyEXMenuItem);
        let SynthwavebyeXodeBANewRetroEXMenuItem = NSMenuItem(title: "BA New Retro EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SynthwavebyeXodeBANewRetroEXMenuItem.tag = 187
        SynthwavebyeXodeBANewRetroEXMenuItem.target = self
        SynthwavebyeXodeMenu.addItem(SynthwavebyeXodeBANewRetroEXMenuItem);
        let SynthwavebyeXodeBAOverdrivenEXMenuItem = NSMenuItem(title: "BA Overdriven EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SynthwavebyeXodeBAOverdrivenEXMenuItem.tag = 188
        SynthwavebyeXodeBAOverdrivenEXMenuItem.target = self
        SynthwavebyeXodeMenu.addItem(SynthwavebyeXodeBAOverdrivenEXMenuItem);
        let SynthwavebyeXodeBAProdigalEXMenuItem = NSMenuItem(title: "BA Prodigal EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SynthwavebyeXodeBAProdigalEXMenuItem.tag = 189
        SynthwavebyeXodeBAProdigalEXMenuItem.target = self
        SynthwavebyeXodeMenu.addItem(SynthwavebyeXodeBAProdigalEXMenuItem);
        let SynthwavebyeXodeBAPuncherEXMenuItem = NSMenuItem(title: "BA Puncher EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SynthwavebyeXodeBAPuncherEXMenuItem.tag = 190
        SynthwavebyeXodeBAPuncherEXMenuItem.target = self
        SynthwavebyeXodeMenu.addItem(SynthwavebyeXodeBAPuncherEXMenuItem);
        let SynthwavebyeXodeBAResoEXMenuItem = NSMenuItem(title: "BA Reso EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SynthwavebyeXodeBAResoEXMenuItem.tag = 191
        SynthwavebyeXodeBAResoEXMenuItem.target = self
        SynthwavebyeXodeMenu.addItem(SynthwavebyeXodeBAResoEXMenuItem);
        let SynthwavebyeXodeBARogueSyncEXMenuItem = NSMenuItem(title: "BA Rogue Sync EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SynthwavebyeXodeBARogueSyncEXMenuItem.tag = 192
        SynthwavebyeXodeBARogueSyncEXMenuItem.target = self
        SynthwavebyeXodeMenu.addItem(SynthwavebyeXodeBARogueSyncEXMenuItem);
        let SynthwavebyeXodeBASpaceCowboyEXMenuItem = NSMenuItem(title: "BA Space Cowboy EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SynthwavebyeXodeBASpaceCowboyEXMenuItem.tag = 193
        SynthwavebyeXodeBASpaceCowboyEXMenuItem.target = self
        SynthwavebyeXodeMenu.addItem(SynthwavebyeXodeBASpaceCowboyEXMenuItem);
        let SynthwavebyeXodeBAStaccatoEXMenuItem = NSMenuItem(title: "BA Staccato EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SynthwavebyeXodeBAStaccatoEXMenuItem.tag = 194
        SynthwavebyeXodeBAStaccatoEXMenuItem.target = self
        SynthwavebyeXodeMenu.addItem(SynthwavebyeXodeBAStaccatoEXMenuItem);
        let SynthwavebyeXodeBASweepEXMenuItem = NSMenuItem(title: "BA Sweep EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SynthwavebyeXodeBASweepEXMenuItem.tag = 195
        SynthwavebyeXodeBASweepEXMenuItem.target = self
        SynthwavebyeXodeMenu.addItem(SynthwavebyeXodeBASweepEXMenuItem);
        let SynthwavebyeXodeBAThreeSawsEXMenuItem = NSMenuItem(title: "BA Three Saws EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SynthwavebyeXodeBAThreeSawsEXMenuItem.tag = 196
        SynthwavebyeXodeBAThreeSawsEXMenuItem.target = self
        SynthwavebyeXodeMenu.addItem(SynthwavebyeXodeBAThreeSawsEXMenuItem);
        let SynthwavebyeXodeBAToughEXMenuItem = NSMenuItem(title: "BA Tough EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SynthwavebyeXodeBAToughEXMenuItem.tag = 197
        SynthwavebyeXodeBAToughEXMenuItem.target = self
        SynthwavebyeXodeMenu.addItem(SynthwavebyeXodeBAToughEXMenuItem);
        let SynthwavebyeXodeBATurboStarEXMenuItem = NSMenuItem(title: "BA Turbo Star EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SynthwavebyeXodeBATurboStarEXMenuItem.tag = 198
        SynthwavebyeXodeBATurboStarEXMenuItem.target = self
        SynthwavebyeXodeMenu.addItem(SynthwavebyeXodeBATurboStarEXMenuItem);
        let SynthwavebyeXodeLDAncientRelicEXMenuItem = NSMenuItem(title: "LD Ancient Relic EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SynthwavebyeXodeLDAncientRelicEXMenuItem.tag = 199
        SynthwavebyeXodeLDAncientRelicEXMenuItem.target = self
        SynthwavebyeXodeMenu.addItem(SynthwavebyeXodeLDAncientRelicEXMenuItem);
        let SynthwavebyeXodeLDBladeBrassEXMenuItem = NSMenuItem(title: "LD Blade Brass EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SynthwavebyeXodeLDBladeBrassEXMenuItem.tag = 200
        SynthwavebyeXodeLDBladeBrassEXMenuItem.target = self
        SynthwavebyeXodeMenu.addItem(SynthwavebyeXodeLDBladeBrassEXMenuItem);
        let SynthwavebyeXodeLDChipTuneEXMenuItem = NSMenuItem(title: "LD Chip Tune EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SynthwavebyeXodeLDChipTuneEXMenuItem.tag = 201
        SynthwavebyeXodeLDChipTuneEXMenuItem.target = self
        SynthwavebyeXodeMenu.addItem(SynthwavebyeXodeLDChipTuneEXMenuItem);
        let SynthwavebyeXodeLDElegantEXMenuItem = NSMenuItem(title: "LD Elegant EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SynthwavebyeXodeLDElegantEXMenuItem.tag = 202
        SynthwavebyeXodeLDElegantEXMenuItem.target = self
        SynthwavebyeXodeMenu.addItem(SynthwavebyeXodeLDElegantEXMenuItem);
        let SynthwavebyeXodeLDFifthElementEXMenuItem = NSMenuItem(title: "LD Fifth Element EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SynthwavebyeXodeLDFifthElementEXMenuItem.tag = 203
        SynthwavebyeXodeLDFifthElementEXMenuItem.target = self
        SynthwavebyeXodeMenu.addItem(SynthwavebyeXodeLDFifthElementEXMenuItem);
        let SynthwavebyeXodeLDHardSyncEXMenuItem = NSMenuItem(title: "LD Hard Sync EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SynthwavebyeXodeLDHardSyncEXMenuItem.tag = 204
        SynthwavebyeXodeLDHardSyncEXMenuItem.target = self
        SynthwavebyeXodeMenu.addItem(SynthwavebyeXodeLDHardSyncEXMenuItem);
        let SynthwavebyeXodeLDOctaveSawsEXMenuItem = NSMenuItem(title: "LD Octave Saws EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SynthwavebyeXodeLDOctaveSawsEXMenuItem.tag = 205
        SynthwavebyeXodeLDOctaveSawsEXMenuItem.target = self
        SynthwavebyeXodeMenu.addItem(SynthwavebyeXodeLDOctaveSawsEXMenuItem);
        let SynthwavebyeXodeLDOdysseyEXMenuItem = NSMenuItem(title: "LD Odyssey EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SynthwavebyeXodeLDOdysseyEXMenuItem.tag = 206
        SynthwavebyeXodeLDOdysseyEXMenuItem.target = self
        SynthwavebyeXodeMenu.addItem(SynthwavebyeXodeLDOdysseyEXMenuItem);
        let SynthwavebyeXodeLDPoodlesEXMenuItem = NSMenuItem(title: "LD Poodles EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SynthwavebyeXodeLDPoodlesEXMenuItem.tag = 207
        SynthwavebyeXodeLDPoodlesEXMenuItem.target = self
        SynthwavebyeXodeMenu.addItem(SynthwavebyeXodeLDPoodlesEXMenuItem);
        let SynthwavebyeXodeLDProgressiveEXMenuItem = NSMenuItem(title: "LD Progressive EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SynthwavebyeXodeLDProgressiveEXMenuItem.tag = 208
        SynthwavebyeXodeLDProgressiveEXMenuItem.target = self
        SynthwavebyeXodeMenu.addItem(SynthwavebyeXodeLDProgressiveEXMenuItem);
        let SynthwavebyeXodeLDPulseWidthEXMenuItem = NSMenuItem(title: "LD Pulse Width EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SynthwavebyeXodeLDPulseWidthEXMenuItem.tag = 209
        SynthwavebyeXodeLDPulseWidthEXMenuItem.target = self
        SynthwavebyeXodeMenu.addItem(SynthwavebyeXodeLDPulseWidthEXMenuItem);
        let SynthwavebyeXodeLDSourceEXMenuItem = NSMenuItem(title: "LD Source EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SynthwavebyeXodeLDSourceEXMenuItem.tag = 210
        SynthwavebyeXodeLDSourceEXMenuItem.target = self
        SynthwavebyeXodeMenu.addItem(SynthwavebyeXodeLDSourceEXMenuItem);
        let SynthwavebyeXodeLDSplashWaveEXMenuItem = NSMenuItem(title: "LD Splash Wave EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SynthwavebyeXodeLDSplashWaveEXMenuItem.tag = 211
        SynthwavebyeXodeLDSplashWaveEXMenuItem.target = self
        SynthwavebyeXodeMenu.addItem(SynthwavebyeXodeLDSplashWaveEXMenuItem);
        let SynthwavebyeXodeLDTapeLeadEXMenuItem = NSMenuItem(title: "LD Tape Lead EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SynthwavebyeXodeLDTapeLeadEXMenuItem.tag = 212
        SynthwavebyeXodeLDTapeLeadEXMenuItem.target = self
        SynthwavebyeXodeMenu.addItem(SynthwavebyeXodeLDTapeLeadEXMenuItem);
        let SynthwavebyeXodeLDUnstableEXMenuItem = NSMenuItem(title: "LD Unstable EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SynthwavebyeXodeLDUnstableEXMenuItem.tag = 213
        SynthwavebyeXodeLDUnstableEXMenuItem.target = self
        SynthwavebyeXodeMenu.addItem(SynthwavebyeXodeLDUnstableEXMenuItem);
        let SynthwavebyeXodeSYBerlinSchoolEXMenuItem = NSMenuItem(title: "SY Berlin School EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SynthwavebyeXodeSYBerlinSchoolEXMenuItem.tag = 214
        SynthwavebyeXodeSYBerlinSchoolEXMenuItem.target = self
        SynthwavebyeXodeMenu.addItem(SynthwavebyeXodeSYBerlinSchoolEXMenuItem);
        let SynthwavebyeXodeSYCrystalEXMenuItem = NSMenuItem(title: "SY Crystal EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SynthwavebyeXodeSYCrystalEXMenuItem.tag = 215
        SynthwavebyeXodeSYCrystalEXMenuItem.target = self
        SynthwavebyeXodeMenu.addItem(SynthwavebyeXodeSYCrystalEXMenuItem);
        let SynthwavebyeXodeSYGentleNightEXMenuItem = NSMenuItem(title: "SY Gentle Night EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SynthwavebyeXodeSYGentleNightEXMenuItem.tag = 216
        SynthwavebyeXodeSYGentleNightEXMenuItem.target = self
        SynthwavebyeXodeMenu.addItem(SynthwavebyeXodeSYGentleNightEXMenuItem);
        let SynthwavebyeXodeSYHighLifeEXMenuItem = NSMenuItem(title: "SY High Life EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SynthwavebyeXodeSYHighLifeEXMenuItem.tag = 217
        SynthwavebyeXodeSYHighLifeEXMenuItem.target = self
        SynthwavebyeXodeMenu.addItem(SynthwavebyeXodeSYHighLifeEXMenuItem);
        let SynthwavebyeXodeSYNewRetroWaveEXMenuItem = NSMenuItem(title: "SY New Retro Wave EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SynthwavebyeXodeSYNewRetroWaveEXMenuItem.tag = 218
        SynthwavebyeXodeSYNewRetroWaveEXMenuItem.target = self
        SynthwavebyeXodeMenu.addItem(SynthwavebyeXodeSYNewRetroWaveEXMenuItem);
        let SynthwavebyeXodeSYNoiseFallEXMenuItem = NSMenuItem(title: "SY Noise Fall EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SynthwavebyeXodeSYNoiseFallEXMenuItem.tag = 219
        SynthwavebyeXodeSYNoiseFallEXMenuItem.target = self
        SynthwavebyeXodeMenu.addItem(SynthwavebyeXodeSYNoiseFallEXMenuItem);
        let SynthwavebyeXodeSYNoiseRiseEXMenuItem = NSMenuItem(title: "SY Noise Rise EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SynthwavebyeXodeSYNoiseRiseEXMenuItem.tag = 220
        SynthwavebyeXodeSYNoiseRiseEXMenuItem.target = self
        SynthwavebyeXodeMenu.addItem(SynthwavebyeXodeSYNoiseRiseEXMenuItem);
        let SynthwavebyeXodeSYOvertoneEXMenuItem = NSMenuItem(title: "SY Overtone EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SynthwavebyeXodeSYOvertoneEXMenuItem.tag = 221
        SynthwavebyeXodeSYOvertoneEXMenuItem.target = self
        SynthwavebyeXodeMenu.addItem(SynthwavebyeXodeSYOvertoneEXMenuItem);
        let SynthwavebyeXodeSYResonatingEXMenuItem = NSMenuItem(title: "SY Resonating EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SynthwavebyeXodeSYResonatingEXMenuItem.tag = 222
        SynthwavebyeXodeSYResonatingEXMenuItem.target = self
        SynthwavebyeXodeMenu.addItem(SynthwavebyeXodeSYResonatingEXMenuItem);
        let SynthwavebyeXodeSYRicochetEXMenuItem = NSMenuItem(title: "SY Ricochet EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SynthwavebyeXodeSYRicochetEXMenuItem.tag = 223
        SynthwavebyeXodeSYRicochetEXMenuItem.target = self
        SynthwavebyeXodeMenu.addItem(SynthwavebyeXodeSYRicochetEXMenuItem);
        let SynthwavebyeXodeSYSavvyEXMenuItem = NSMenuItem(title: "SY Savvy EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SynthwavebyeXodeSYSavvyEXMenuItem.tag = 224
        SynthwavebyeXodeSYSavvyEXMenuItem.target = self
        SynthwavebyeXodeMenu.addItem(SynthwavebyeXodeSYSavvyEXMenuItem);
        let SynthwavebyeXodeSYSidTrillEXMenuItem = NSMenuItem(title: "SY Sid Trill EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SynthwavebyeXodeSYSidTrillEXMenuItem.tag = 225
        SynthwavebyeXodeSYSidTrillEXMenuItem.target = self
        SynthwavebyeXodeMenu.addItem(SynthwavebyeXodeSYSidTrillEXMenuItem);
        let SynthwavebyeXodeSYSimpleSawEXMenuItem = NSMenuItem(title: "SY Simple Saw EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SynthwavebyeXodeSYSimpleSawEXMenuItem.tag = 226
        SynthwavebyeXodeSYSimpleSawEXMenuItem.target = self
        SynthwavebyeXodeMenu.addItem(SynthwavebyeXodeSYSimpleSawEXMenuItem);
        let SynthwavebyeXodeSYSynthwaveEXMenuItem = NSMenuItem(title: "SY Synthwave EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SynthwavebyeXodeSYSynthwaveEXMenuItem.tag = 227
        SynthwavebyeXodeSYSynthwaveEXMenuItem.target = self
        SynthwavebyeXodeMenu.addItem(SynthwavebyeXodeSYSynthwaveEXMenuItem);
        let SynthwavebyeXodeSYThinPickerEXMenuItem = NSMenuItem(title: "SY Thin Picker EX", action: #selector(presetListItemClicked(sender:)), keyEquivalent: "")
        SynthwavebyeXodeSYThinPickerEXMenuItem.tag = 228
        SynthwavebyeXodeSYThinPickerEXMenuItem.target = self
        SynthwavebyeXodeMenu.addItem(SynthwavebyeXodeSYThinPickerEXMenuItem);
        // %END_GENERATE_PRESETS%
        
        if let event = NSApplication.shared.currentEvent {
            NSMenu.popUpContextMenu(menu, with: event, for: view)
        }
    }
    
    @objc func presetListItemClicked(sender: NSMenuItem) {
        NSLog("BlamVST: presetListItemClicked \(sender.tag)")
        bridge.setProgram(Int32(sender.tag))
        bridge.refreshProgram()
    }
}
