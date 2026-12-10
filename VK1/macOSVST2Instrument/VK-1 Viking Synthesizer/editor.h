//
//  editor.hpp
//  macOSVST2Instrument
//
//  Created by Andrew John Best on 9/17/17.
//
//

#ifndef editor_hpp
#define editor_hpp

#define WIDTH 1024
#define HEIGHT 564

#include <stdio.h>

class editor_t : AEffEditor
{
private:
    char *presetName;
public:
    ERect *myRect;
    VSTViewController *myViewController;
    
    editor_t(AudioEffect* effect = 0);
    ~editor_t();
    AudioEffect* getEffect(void);
    bool getRect (ERect** rect);
    bool open (void* ptr);
    void close(void);
    void setGateLEDToEditorFromDSP(int value);
    void setParameterToEditorFromDSP(int index, float value);
    void setPresetToEditorFromDSP(int preset);
    void setPresetNameToEditorFromDSP(const char *newPresetName);
    const char* getPresetNameToDSPFromEditor(void);
};

#endif /* editor_hpp */
