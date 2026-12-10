//
//  editor.cpp
//  macOSVST2Instrument
//
//  Created by Andrew John Best on 9/17/17.
//
//

#import <Cocoa/Cocoa.h>
#import "VK_1_Viking_Synthesizer-Swift.h"
#include "audioeffectx.h"
#include "aeffeditor.h"
#include "editor.h"
#import "bridge.h"

editor_t::editor_t (AudioEffect* effect) : AEffEditor (effect) {
    VSTViewController *viewController = [[VSTViewController alloc] initWithNibName:@"VSTViewController" bundle:nil];
    bridge_t *bridge = [[bridge_t alloc] init];
    [bridge setSynth:effect];
    viewController.bridge = bridge;
    myViewController = viewController;
    [myViewController initUI];
    myRect = new ERect{0, 0, HEIGHT, WIDTH};
    presetName = new char[4*kVstMaxProgNameLen];
}

editor_t::~editor_t ()
{
    if (myViewController.bridge != nil) {
        myViewController.bridge = nil;
    }
    if (myViewController != nil) {
        myViewController = nil;
    }
    delete myRect;
    delete presetName;
}

AudioEffect* editor_t::getEffect(void) {
    return effect;
}

bool editor_t::getRect (ERect** rect) {
    *rect = myRect;
    return true;
}

bool editor_t::open (void* ptr) {
    if (myViewController != nil && myViewController.bridge != nil) {
        [myViewController initParameters];
    }
    NSView *parentView = (__bridge NSView*)ptr;
    if ([parentView respondsToSelector:@selector(addSubview:)] && myViewController != nil) {
        [parentView addSubview:[myViewController view]];
        return true;
    }
    else {
        return false;
    }
}

void editor_t::close(void) {
    if (myViewController != nil && myViewController.bridge != nil) {
        [myViewController deinitParameters];
    }
}

void editor_t::setGateLEDToEditorFromDSP(int value) {
    if (myViewController != nil && myViewController.bridge != nil) {
        [myViewController.bridge setGateLEDToGUIFromDSP:value];
    }
}

void editor_t::setParameterToEditorFromDSP(int index, float value) {
    if (myViewController != nil && myViewController.bridge != nil) {
        [myViewController.bridge setParameterToGUIFromDSP:index value:value];
    }
}

void editor_t::setPresetToEditorFromDSP(int preset) {
    if (myViewController != nil && myViewController.bridge != nil) {
        [myViewController.bridge setPresetToGUIFromDSP:preset];
    }
}

void editor_t::setPresetNameToEditorFromDSP(const char *newPresetName) {
    strncpy(presetName, newPresetName, 4*kVstMaxProgNameLen);
    if (myViewController != nil && myViewController.bridge != nil) {
        [myViewController.bridge setPresetNameToGUIFromDSP:presetName];
    }
}

const char* editor_t::getPresetNameToDSPFromEditor(void) {
    if (myViewController != nil && myViewController.bridge != nil) {
        const char *curPresetName = [myViewController.bridge.currentPresetName cStringUsingEncoding:NSUTF8StringEncoding];
        strncpy(presetName, curPresetName, 4*kVstMaxProgNameLen);
    }
    else {
        vst_strncpy(presetName, "Error", kVstMaxProgNameLen);
    }
    return presetName;
}
