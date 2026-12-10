//
//  AudioUnitViewController.swift
//  macOSAUInstrumentExtension
//
//  Created by Andrew John Best on 7/14/17.
//  Copyright © 2017 Blamsoft, Inc. All rights reserved.
//

import Cocoa

public class VSTViewController: NSViewController, NSOpenSavePanelDelegate, XMLParserDelegate {
    @objc var bridge: bridge_t?;
    //let userInterfaceQueue = DispatchQueue(label: "com.blamsoft.userinterface", qos: DispatchQoS.userInteractive)
    @IBOutlet weak var errorMessage: NSTextField!
    @IBOutlet weak var patchDisplay: NSTextField!
       
    override init(nibName nibNameOrNil: NSNib.Name?, bundle nibBundleOrNil: Bundle?) {
        NSLog("BlamVST: init(nibName nibNameOrNil: String?, bundle nibBundleOrNil: Bundle?)")
       
        let bundle = Bundle(for: type(of: self))
        super.init(nibName: nibNameOrNil, bundle: bundle)
        
        var topLevelObjects: NSArray? = NSArray()
        bundle.loadNibNamed("VSTViewController", owner: self, topLevelObjects: &topLevelObjects)
        let views = topLevelObjects?.filter { $0 is NSView }
        if let view = views?[0] as? MainView {
            self.view = view
        }
    }
       
    required public init?(coder aDecoder: NSCoder) {
        super.init(coder: aDecoder)
        NSLog("BlamVST: init(coder: aDecoder)")
    }
       
    public override func viewDidLoad() {
        super.viewDidLoad()
        NSLog("BlamVST: viewDidLoad")
    }
    
    public override func viewWillAppear() {
        super.viewWillAppear()
        NSLog("BlamVST: viewWillAppear")
    }
    
    public override func viewWillLayout() {
        super.viewWillLayout()
        NSLog("BlamVST: viewWillLayout")
    }
    
    public override func viewWillTransition(to newSize: NSSize) {
        super.viewWillTransition(to: newSize)
        NSLog("BlamVST: viewWillTransition")
    }
    
    @IBAction func patchDisplayOverlayButtonClicked(_ sender: Any) {
        presetListPopUpMenu()
        builtInPresetArrowMode = true
    }
    
    var builtInPresetArrowMode:Bool = true
    
    @IBAction func patchDownArrowButtonClicked(_ sender: Any) {
        NSLog("BlamVST: Down Arrow")
        if builtInPresetArrowMode {
            var curProgram = bridge!.getProgram()
            curProgram = curProgram + 1
            curProgram = curProgram % bridge!.getNumPrograms()
            bridge!.setProgram(curProgram)
        }
        else if curDirectoryFiles.count > 0 {
            curDirectoryFileNum = curDirectoryFileNum + 1
            curDirectoryFileNum = curDirectoryFileNum % curDirectoryFiles.count
            loadPatch(url: curDirectoryFiles[curDirectoryFileNum])
        }
    }
    
    @IBAction func patchUpArrowButtonClicked(_ sender: Any) {
        NSLog("BlamVST: Up Arrow")
        if builtInPresetArrowMode {
            var curProgram = bridge!.getProgram()
            curProgram = curProgram - 1
            if curProgram < 0 {
                curProgram = curProgram + bridge!.getNumPrograms()
            }
            bridge!.setProgram(curProgram)
        }
        else if curDirectoryFiles.count > 0 {
            curDirectoryFileNum = curDirectoryFileNum - 1
            if curDirectoryFileNum < 0 {
                curDirectoryFileNum = curDirectoryFileNum + curDirectoryFiles.count
            }
            loadPatch(url: curDirectoryFiles[curDirectoryFileNum])
        }
    }
    
    @IBAction func patchBrowseButtonClicked(_ sender: Any) {
        browseForPatchToLoad()
    }
    
    @IBAction func patchSaveButtonClicked(_ sender: Any) {
        browseForPatchToSave()
    }
    
    func presetListPopUpMenu() {
        let presetList = PresetList(bridge: bridge!)
        presetList.presentPresetList(view: view)
    }
    
    var patchLoadDialogue = NSOpenPanel();
    
    func browseForPatchToLoad() {
        patchLoadDialogue = NSOpenPanel();
        
        patchLoadDialogue.title                   = "Choose a .repatch file";
        patchLoadDialogue.showsResizeIndicator    = true;
        patchLoadDialogue.showsHiddenFiles        = false;
        patchLoadDialogue.canChooseDirectories    = false;
        patchLoadDialogue.canCreateDirectories    = true;
        patchLoadDialogue.allowsMultipleSelection = false;
        patchLoadDialogue.allowedFileTypes        = ["repatch"];
        patchLoadDialogue.delegate                = self
        
        let originalPatch = self.patchDisplay.stringValue
        
        if (patchLoadDialogue.runModal() == NSApplication.ModalResponse.OK) {
            let url = patchLoadDialogue.url // Pathname of the file
            if (url != nil) {
                self.loadPatch(url: url!)
                self.getDirectoryFiles(dirUrl: url!.deletingLastPathComponent())
                builtInPresetArrowMode = false
            }
        }
        else {
            self.patchDisplay.stringValue = originalPatch
            if builtInPresetArrowMode {
                bridge!.refreshProgram()
            }
        }
        patchLoadDialogue.delegate = nil
    }
    
    public func panelSelectionDidChange(_ sender: Any?) {
        if let url = patchLoadDialogue.url {
            loadPatch(url: url)
        }
    }
    
    var curProperty: String = ""
    var deviceProductID: String = ""
    var envModFound: Bool = false
    var savedFullState: [String : Any]?
    
    func loadPatch(url: URL) {
        NSLog("BlamVST: loadPatch \(url.path)")
        let fileManager = FileManager()
        var isDir: ObjCBool = false
        fileManager.fileExists(atPath: url.path, isDirectory: &isDir)
        var xmlString: String
        if isDir.boolValue {
            //NSLog("BlamVST: directory")
            return
        }
        do {
            xmlString = try String(contentsOf: url, encoding: String.Encoding.utf8)
        }
        catch {
            NSLog("BlamVST: \(error)")
            let alert = NSAlert()
            alert.messageText = "Cannot access patch file"
            alert.informativeText = "Error reading the patch file location"
            alert.alertStyle = NSAlert.Style.warning
            alert.addButton(withTitle: "OK")
            alert.runModal()
            return
        }
        let parser = XMLParser(data: xmlString.data(using: String.Encoding.utf8)!)
        parser.delegate = self;
        curProperty = ""
        envModFound = false
        //savedFullState = audioUnit?.fullState
        let success = parser.parse()
        if (!success) {
            NSLog("BlamVST: Not a recognized patch file")
            let alert = NSAlert()
            alert.messageText = "Patch invalid"
            alert.informativeText = "Not a recognized patch file"
            alert.alertStyle = NSAlert.Style.warning
            alert.addButton(withTitle: "OK")
            alert.runModal()
            return
        }
        bridge!.setParameterToDSPFromGUI(GLIDE_ON, value: 1)
        bridge!.glide_on = 1;
        //if (!envModFound) {
        //    env_mod_parameter?.setValue(1, originator: parameterObserverToken!)
        //}
        let fileName:NSString = url.lastPathComponent as NSString
        patchDisplay.stringValue = fileName.deletingPathExtension
        bridge!.currentPresetName = patchDisplay.stringValue
        parser.delegate = nil;
    }
    
    public func parser(_ parser: XMLParser, parseErrorOccurred parseError: Error) {
        NSLog("BlamVST: \(parseError.localizedDescription)")
    }
    
    public func parserDidStartDocument(_ parser: XMLParser) {
        print("BlamVST: parser started")
    }
    
    public func parserDidEndDocument(_ parser: XMLParser) {
        print("BlamVST: parser ended")
    }
    
    public func parser(_ parser: XMLParser, didStartElement elementName: String, namespaceURI: String?, qualifiedName qName: String?, attributes attributeDict: [String : String]) {
        //NSLog("BlamVST: parse: elementName: \(elementName)")
        for attribute in attributeDict {
            if (attribute.key == "deviceProductID") {
                deviceProductID = attribute.value
            }
            else if (attribute.key == "property") {
                //NSLog("BlamVST: parse: \"\(attribute.value)\"")
                curProperty = attribute.value
            }
        }
    }
    
    var curDirectoryFiles: [URL] = []
    var curDirectoryFileNum: Int = 0
    var curFactoryPresetNum: Int = 0
    
    func getDirectoryFiles(dirUrl: URL) {
        let fileManager = FileManager.default
        var contents: [URL] = []
        do {
            contents = try fileManager.contentsOfDirectory(at: dirUrl, includingPropertiesForKeys: nil, options: [])
        }
        catch {
            NSLog("BlamVST: \(error)")
        }
        curDirectoryFiles = []
        for fileURL in contents {
            if fileURL.pathExtension == "repatch" {
                curDirectoryFiles.append(fileURL)
            }
        }
        curDirectoryFiles = curDirectoryFiles.sorted { $0.path.localizedCaseInsensitiveCompare($1.path) == ComparisonResult.orderedAscending }
        var fileNum: Int = 0
        for fileURL in curDirectoryFiles {
            let fileName:NSString = fileURL.lastPathComponent as NSString
            if fileName.deletingPathExtension == patchDisplay.stringValue {
                curDirectoryFileNum = fileNum
            }
            fileNum += 1
        }
    }
    
    var patchSaveDialogue = NSSavePanel()
    
    func browseForPatchToSave() {
        self.patchSaveDialogue = NSSavePanel();
        
        self.patchSaveDialogue.title                   = "Choose a .repatch file";
        self.patchSaveDialogue.showsResizeIndicator    = true;
        self.patchSaveDialogue.showsHiddenFiles        = false;
        self.patchSaveDialogue.canCreateDirectories    = true;
        self.patchSaveDialogue.allowedFileTypes        = ["repatch"];
        self.patchSaveDialogue.delegate                = self
        
        if (self.patchSaveDialogue.runModal() == NSApplication.ModalResponse.OK) {
            let url = self.patchSaveDialogue.url // Pathname of the file
            if (url != nil) {
                self.savePatch(url: url!)
                self.getDirectoryFiles(dirUrl: url!.deletingLastPathComponent())
                builtInPresetArrowMode = false
            }
        }
        self.patchSaveDialogue.delegate = nil
    }
    
    func savePatch(url: URL) {
        NSLog("BlamVST: savePatch: \(url.path)")
        let fileManager = FileManager()
        let success = fileManager.createFile(atPath: url.path, contents: Data(), attributes: nil)
        if (!success) {
            NSLog("BlamVST: Could not create file")
            let alert = NSAlert()
            alert.messageText = "Patch file error"
            alert.informativeText = "Cannot create patch file"
            alert.alertStyle = NSAlert.Style.warning
            alert.addButton(withTitle: "OK")
            alert.runModal()
        }
        let root = XMLElement(name: "JukeboxPatch")
        root.addAttribute(XMLNode.attribute(withName: "version", stringValue: "1.0") as! XMLNode)
        let xmlDocument = XMLDocument(rootElement: root)
        xmlDocument.version = "1.0"
        root.addChild(XMLElement(name: "DeviceNameInEnglish", stringValue:"VK-1 Viking Synthesizer"))
        let properties = XMLElement(name: "Properties")
        properties.addAttribute(XMLNode.attribute(withName: "deviceProductID", stringValue: "com.blamsoft.Viking") as! XMLNode)
        properties.addAttribute(XMLNode.attribute(withName: "deviceVersion", stringValue: "1.1.2") as! XMLNode)
        let customProperties = XMLElement(name: "Object")
        customProperties.addAttribute(XMLNode.attribute(withName: "name", stringValue: "custom_properties") as! XMLNode)
        for i in 0 ..< bridge!.getNumParametersToGUIFromDSP() {
            let identifier = getParameterName(index: Int(i))
            var typeString = "number"
            if (identifier == "pitch_bend" || identifier == "mod_wheel") {
                continue
            }
            if (identifier == "osc2_freq_semitones" || identifier == "osc3_freq_semitones") {
                continue
            }
            if (identifier == "glide_on") {
                continue
            }
            if (identifier == "resonance_compensation") {
                continue
            }
            var patchValueString = calculatePatchValueString(identifier: identifier)
            if (identifier == "glide") {
                if getParameterValue(identifier: "glide_on") == 0 { // glide off
                    patchValueString = "0"
                }
            }
            if (identifier == "osc2_freq_sensitivity" || identifier == "osc3_freq_sensitivity" || identifier == "release_on") {
                // do not include semitones mode
                if patchValueString == "1" {
                    patchValueString = "true"
                }
                else {
                    patchValueString = "false"
                }
                typeString = "boolean"
            }
            if (identifier == "osc2_freq_normal") {
                if calculatePatchValueString(identifier: "osc2_freq_sensitivity") == "2" { // semitones
                    patchValueString = "\(Float(calculatePatchValueString(identifier: "osc2_freq_semitones"))!/14)"
                }
            }
            if (identifier == "osc3_freq_normal") {
                if calculatePatchValueString(identifier: "osc3_freq_sensitivity") == "2"  { // semitones
                    patchValueString = "\(Float(calculatePatchValueString(identifier: "osc3_freq_semitones"))!/14)"
                }
            }
            if (identifier == "mw_source" || identifier == "on_source") {
                var value:Int = Int(calculatePatchValueString(identifier: identifier))!
                if value > 3 {
                    value = value + 1
                }
                patchValueString = "\(value)"
            }
            if (identifier == "mw_pgm_dest" || identifier == "on_pgm_dest") {
                var value:Int = Int(calculatePatchValueString(identifier: identifier))!
                if value > 3 {
                    value = value + 1
                }
                patchValueString = "\(value)"
            }
            if (identifier == "mw_pgm_shaping" || identifier == "on_pgm_shaping") {
                var value:Int = Int(calculatePatchValueString(identifier: identifier))!
                if value > 17 {
                    value = value + 3
                }
                else if value > 4 {
                    value = value + 2
                }
                patchValueString = "\(value)"
            }
            let propertyValue = XMLElement(name: "Value", stringValue:patchValueString)
            propertyValue.addAttribute(XMLNode.attribute(withName: "property", stringValue: identifier) as! XMLNode)
            propertyValue.addAttribute(XMLNode.attribute(withName: "type", stringValue: typeString) as! XMLNode)
            customProperties.addChild(propertyValue)
        }
        properties.addChild(customProperties)
        root.addChild(properties)
        let xmlOptions: XMLNode.Options = [.nodePrettyPrint, .nodeCompactEmptyElement]
        let xmlString = xmlDocument.xmlString(options: XMLNode.Options(rawValue: XMLNode.Options.RawValue(Int(xmlOptions.rawValue))))
        do {
            try xmlString.write(toFile: url.path, atomically: false, encoding: String.Encoding.utf8)
        }
        catch {
            NSLog("BlamVST: Could not write to file")
            let alert = NSAlert()
            alert.messageText = "Patch file error"
            alert.informativeText = "Cannot write patch file"
            alert.alertStyle = NSAlert.Style.warning
            alert.addButton(withTitle: "OK")
            alert.runModal()
        }
        let fileName:NSString = url.lastPathComponent as NSString
        patchDisplay.stringValue = fileName.deletingPathExtension
        bridge!.currentPresetName = patchDisplay.stringValue
    }

    // %GENERATE%
    public func calculatePatchValueString(identifier: String) -> String {
        let value: Float = getParameterValue(identifier: identifier)
        var result: String = ""
        if identifier == "pitch_range" {
            result = "\(Int(value*(24-1) + 0.5))"
        }
        if identifier == "pitch_bend" {
            result = "\(value)"
        }
        if identifier == "mod_wheel" {
            result = "\(value)"
        }
        if identifier == "lfo_rate_normal" {
            result = "\(value)"
        }
        if identifier == "lfo_rate_synced" {
            result = "\(Int(value*(20-1) + 0.5))"
        }
        if identifier == "lfo_sync" {
            result = "\(Int(value*(4-1) + 0.5))"
        }
        if identifier == "fine_tune" {
            result = "\(value)"
        }
        if identifier == "glide_rate" {
            result = "\(value)"
        }
        if identifier == "mw_source" {
            result = "\(Int(value*(5-1) + 0.5))"
        }
        if identifier == "mw_destination" {
            result = "\(Int(value*(6-1) + 0.5))"
        }
        if identifier == "mw_shaping" {
            result = "\(Int(value*(4-1) + 0.5))"
        }
        if identifier == "mw_amount" {
            result = "\(value)"
        }
        if identifier == "on_source" {
            result = "\(Int(value*(5-1) + 0.5))"
        }
        if identifier == "on_destination" {
            result = "\(Int(value*(6-1) + 0.5))"
        }
        if identifier == "on_shaping" {
            result = "\(Int(value*(4-1) + 0.5))"
        }
        if identifier == "on_amount" {
            result = "\(value)"
        }
        if identifier == "osc1_octave" {
            result = "\(Int(value*(6-1) + 0.5))"
        }
        if identifier == "osc1_wave" {
            result = "\(value)"
        }
        if identifier == "one_two_sync" {
            result = "\(Int(value*(2-1) + 0.5))"
        }
        if identifier == "osc2_freq_normal" {
            result = "\(value)"
        }
        if identifier == "osc2_freq_sensitive" {
            result = "\(value)"
        }
        if identifier == "osc2_freq_semitones" {
            result = "\(Int(value*14 + 0.5))"
        }
        if identifier == "osc2_octave" {
            result = "\(Int(value*(6-1) + 0.5))"
        }
        if identifier == "osc2_wave" {
            result = "\(value)"
        }
        if identifier == "osc3_freq_normal" {
            result = "\(value)"
        }
        if identifier == "osc3_freq_sensitive" {
            result = "\(value)"
        }
        if identifier == "osc3_freq_semitones" {
            result = "\(Int(value*14 + 0.5))"
        }
        if identifier == "osc3_octave" {
            result = "\(Int(value*(6-1) + 0.5))"
        }
        if identifier == "osc3_wave" {
            result = "\(value)"
        }
        if identifier == "three_one_fm" {
            result = "\(Int(value*(2-1) + 0.5))"
        }
        if identifier == "three_kb_control" {
            result = "\(Int(value*(2-1) + 0.5))"
        }
        if identifier == "three_frequency" {
            result = "\(Int(value*(2-1) + 0.5))"
        }
        if identifier == "osc1_mix" {
            result = "\(value)"
        }
        if identifier == "osc1_on" {
            result = "\(Int(value*(2-1) + 0.5))"
        }
        if identifier == "osc2_mix" {
            result = "\(value)"
        }
        if identifier == "osc2_on" {
            result = "\(Int(value*(2-1) + 0.5))"
        }
        if identifier == "osc3_mix" {
            result = "\(value)"
        }
        if identifier == "osc3_on" {
            result = "\(Int(value*(2-1) + 0.5))"
        }
        if identifier == "noise_mix" {
            result = "\(value)"
        }
        if identifier == "noise_on" {
            result = "\(Int(value*(2-1) + 0.5))"
        }
        if identifier == "cutoff" {
            result = "\(value)"
        }
        if identifier == "spacing" {
            result = "\(value)"
        }
        if identifier == "resonance" {
            result = "\(value)"
        }
        if identifier == "resonance_compensation" {
            result = "\(value)"
        }
        if identifier == "kb_cont_amount" {
            result = "\(value)"
        }
        if identifier == "mode" {
            result = "\(Int(value*(2-1) + 0.5))"
        }
        if identifier == "filter_attack" {
            result = "\(value)"
        }
        if identifier == "filter_decay" {
            result = "\(value)"
        }
        if identifier == "filter_sustain" {
            result = "\(value)"
        }
        if identifier == "filter_release" {
            result = "\(value)"
        }
        if identifier == "filter_amount" {
            result = "\(value)"
        }
        if identifier == "volume_attack" {
            result = "\(value)"
        }
        if identifier == "volume_decay" {
            result = "\(value)"
        }
        if identifier == "volume_sustain" {
            result = "\(value)"
        }
        if identifier == "volume_release" {
            result = "\(value)"
        }
        if identifier == "master_volume" {
            result = "\(value)"
        }
        if identifier == "mw_pgm_source" {
            result = "\(Int(value*(15-1) + 0.5))"
        }
        if identifier == "mw_pgm_dest" {
            result = "\(Int(value*(9-1) + 0.5))"
        }
        if identifier == "mw_pgm_shaping" {
            result = "\(Int(value*(36-1) + 0.5))"
        }
        if identifier == "on_pgm_source" {
            result = "\(Int(value*(15-1) + 0.5))"
        }
        if identifier == "on_pgm_dest" {
            result = "\(Int(value*(9-1) + 0.5))"
        }
        if identifier == "on_pgm_shaping" {
            result = "\(Int(value*(36-1) + 0.5))"
        }
        if identifier == "lp_poles" {
            result = "\(Int(value*(4-1) + 0.5))"
        }
        if identifier == "hp_poles" {
            result = "\(Int(value*(4-1) + 0.5))"
        }
        if identifier == "filter_circuit" {
            result = "\(Int(value*(6-1) + 0.5))"
        }
        if identifier == "noise_circuit" {
            result = "\(Int(value*(3-1) + 0.5))"
        }
        if identifier == "gate" {
            result = "\(Int(value*(3-1) + 0.5))"
        }
        if identifier == "kb_mode" {
            result = "\(Int(value*(4-1) + 0.5))"
        }
        if identifier == "osc2_freq_sensitivity" {
            result = "\(Int(value*(3-1) + 0.5))"
        }
        if identifier == "osc3_freq_sensitivity" {
            result = "\(Int(value*(3-1) + 0.5))"
        }
        if identifier == "glide_on" {
            result = "\(Int(value*(2-1) + 0.5))"
        }
        if identifier == "release_on" {
            result = "\(Int(value*(2-1) + 0.5))"
        }
        if identifier == "osc1_stretch" {
            result = "\(value)"
        }
        if identifier == "osc2_stretch" {
            result = "\(value)"
        }
        if identifier == "osc3_stretch" {
            result = "\(value)"
        }
        if identifier == "drift_amount" {
            result = "\(Int(value*127 + 0.5))"
        }
        return result
    }
    
    public func getParameterName(index: Int) -> String {
        if index == 0 { return "pitch_range" }
        if index == 1 { return "pitch_bend" }
        if index == 2 { return "mod_wheel" }
        if index == 3 { return "lfo_rate_normal" }
        if index == 4 { return "lfo_rate_synced" }
        if index == 5 { return "lfo_sync" }
        if index == 6 { return "fine_tune" }
        if index == 7 { return "glide_rate" }
        if index == 8 { return "mw_source" }
        if index == 9 { return "mw_destination" }
        if index == 10 { return "mw_shaping" }
        if index == 11 { return "mw_amount" }
        if index == 12 { return "on_source" }
        if index == 13 { return "on_destination" }
        if index == 14 { return "on_shaping" }
        if index == 15 { return "on_amount" }
        if index == 16 { return "osc1_octave" }
        if index == 17 { return "osc1_wave" }
        if index == 18 { return "one_two_sync" }
        if index == 19 { return "osc2_freq_normal" }
        if index == 20 { return "osc2_freq_sensitive" }
        if index == 21 { return "osc2_freq_semitones" }
        if index == 22 { return "osc2_octave" }
        if index == 23 { return "osc2_wave" }
        if index == 24 { return "osc3_freq_normal" }
        if index == 25 { return "osc3_freq_sensitive" }
        if index == 26 { return "osc3_freq_semitones" }
        if index == 27 { return "osc3_octave" }
        if index == 28 { return "osc3_wave" }
        if index == 29 { return "three_one_fm" }
        if index == 30 { return "three_kb_control" }
        if index == 31 { return "three_frequency" }
        if index == 32 { return "osc1_mix" }
        if index == 33 { return "osc1_on" }
        if index == 34 { return "osc2_mix" }
        if index == 35 { return "osc2_on" }
        if index == 36 { return "osc3_mix" }
        if index == 37 { return "osc3_on" }
        if index == 38 { return "noise_mix" }
        if index == 39 { return "noise_on" }
        if index == 40 { return "cutoff" }
        if index == 41 { return "spacing" }
        if index == 42 { return "resonance" }
        if index == 43 { return "resonance_compensation" }
        if index == 44 { return "kb_cont_amount" }
        if index == 45 { return "mode" }
        if index == 46 { return "filter_attack" }
        if index == 47 { return "filter_decay" }
        if index == 48 { return "filter_sustain" }
        if index == 49 { return "filter_release" }
        if index == 50 { return "filter_amount" }
        if index == 51 { return "volume_attack" }
        if index == 52 { return "volume_decay" }
        if index == 53 { return "volume_sustain" }
        if index == 54 { return "volume_release" }
        if index == 55 { return "master_volume" }
        if index == 56 { return "mw_pgm_source" }
        if index == 57 { return "mw_pgm_dest" }
        if index == 58 { return "mw_pgm_shaping" }
        if index == 59 { return "on_pgm_source" }
        if index == 60 { return "on_pgm_dest" }
        if index == 61 { return "on_pgm_shaping" }
        if index == 62 { return "lp_poles" }
        if index == 63 { return "hp_poles" }
        if index == 64 { return "filter_circuit" }
        if index == 65 { return "noise_circuit" }
        if index == 66 { return "gate" }
        if index == 67 { return "kb_mode" }
        if index == 68 { return "osc2_freq_sensitivity" }
        if index == 69 { return "osc3_freq_sensitivity" }
        if index == 70 { return "glide_on" }
        if index == 71 { return "release_on" }
        if index == 72 { return "osc1_stretch" }
        if index == 73 { return "osc2_stretch" }
        if index == 74 { return "osc3_stretch" }
        if index == 75 { return "drift_amount" }
        return ""
    }

    public func getParameterValue(identifier: String) -> Float {
        if identifier == "pitch_range" { return bridge!.getParameterToGUI(fromDSP:0) }
        if identifier == "pitch_bend" { return bridge!.getParameterToGUI(fromDSP:1) }
        if identifier == "mod_wheel" { return bridge!.getParameterToGUI(fromDSP:2) }
        if identifier == "lfo_rate_normal" { return bridge!.getParameterToGUI(fromDSP:3) }
        if identifier == "lfo_rate_synced" { return bridge!.getParameterToGUI(fromDSP:4) }
        if identifier == "lfo_sync" { return bridge!.getParameterToGUI(fromDSP:5) }
        if identifier == "fine_tune" { return bridge!.getParameterToGUI(fromDSP:6) }
        if identifier == "glide_rate" { return bridge!.getParameterToGUI(fromDSP:7) }
        if identifier == "mw_source" { return bridge!.getParameterToGUI(fromDSP:8) }
        if identifier == "mw_destination" { return bridge!.getParameterToGUI(fromDSP:9) }
        if identifier == "mw_shaping" { return bridge!.getParameterToGUI(fromDSP:10) }
        if identifier == "mw_amount" { return bridge!.getParameterToGUI(fromDSP:11) }
        if identifier == "on_source" { return bridge!.getParameterToGUI(fromDSP:12) }
        if identifier == "on_destination" { return bridge!.getParameterToGUI(fromDSP:13) }
        if identifier == "on_shaping" { return bridge!.getParameterToGUI(fromDSP:14) }
        if identifier == "on_amount" { return bridge!.getParameterToGUI(fromDSP:15) }
        if identifier == "osc1_octave" { return bridge!.getParameterToGUI(fromDSP:16) }
        if identifier == "osc1_wave" { return bridge!.getParameterToGUI(fromDSP:17) }
        if identifier == "one_two_sync" { return bridge!.getParameterToGUI(fromDSP:18) }
        if identifier == "osc2_freq_normal" { return bridge!.getParameterToGUI(fromDSP:19) }
        if identifier == "osc2_freq_sensitive" { return bridge!.getParameterToGUI(fromDSP:20) }
        if identifier == "osc2_freq_semitones" { return bridge!.getParameterToGUI(fromDSP:21) }
        if identifier == "osc2_octave" { return bridge!.getParameterToGUI(fromDSP:22) }
        if identifier == "osc2_wave" { return bridge!.getParameterToGUI(fromDSP:23) }
        if identifier == "osc3_freq_normal" { return bridge!.getParameterToGUI(fromDSP:24) }
        if identifier == "osc3_freq_sensitive" { return bridge!.getParameterToGUI(fromDSP:25) }
        if identifier == "osc3_freq_semitones" { return bridge!.getParameterToGUI(fromDSP:26) }
        if identifier == "osc3_octave" { return bridge!.getParameterToGUI(fromDSP:27) }
        if identifier == "osc3_wave" { return bridge!.getParameterToGUI(fromDSP:28) }
        if identifier == "three_one_fm" { return bridge!.getParameterToGUI(fromDSP:29) }
        if identifier == "three_kb_control" { return bridge!.getParameterToGUI(fromDSP:30) }
        if identifier == "three_frequency" { return bridge!.getParameterToGUI(fromDSP:31) }
        if identifier == "osc1_mix" { return bridge!.getParameterToGUI(fromDSP:32) }
        if identifier == "osc1_on" { return bridge!.getParameterToGUI(fromDSP:33) }
        if identifier == "osc2_mix" { return bridge!.getParameterToGUI(fromDSP:34) }
        if identifier == "osc2_on" { return bridge!.getParameterToGUI(fromDSP:35) }
        if identifier == "osc3_mix" { return bridge!.getParameterToGUI(fromDSP:36) }
        if identifier == "osc3_on" { return bridge!.getParameterToGUI(fromDSP:37) }
        if identifier == "noise_mix" { return bridge!.getParameterToGUI(fromDSP:38) }
        if identifier == "noise_on" { return bridge!.getParameterToGUI(fromDSP:39) }
        if identifier == "cutoff" { return bridge!.getParameterToGUI(fromDSP:40) }
        if identifier == "spacing" { return bridge!.getParameterToGUI(fromDSP:41) }
        if identifier == "resonance" { return bridge!.getParameterToGUI(fromDSP:42) }
        if identifier == "resonance_compensation" { return bridge!.getParameterToGUI(fromDSP:43) }
        if identifier == "kb_cont_amount" { return bridge!.getParameterToGUI(fromDSP:44) }
        if identifier == "mode" { return bridge!.getParameterToGUI(fromDSP:45) }
        if identifier == "filter_attack" { return bridge!.getParameterToGUI(fromDSP:46) }
        if identifier == "filter_decay" { return bridge!.getParameterToGUI(fromDSP:47) }
        if identifier == "filter_sustain" { return bridge!.getParameterToGUI(fromDSP:48) }
        if identifier == "filter_release" { return bridge!.getParameterToGUI(fromDSP:49) }
        if identifier == "filter_amount" { return bridge!.getParameterToGUI(fromDSP:50) }
        if identifier == "volume_attack" { return bridge!.getParameterToGUI(fromDSP:51) }
        if identifier == "volume_decay" { return bridge!.getParameterToGUI(fromDSP:52) }
        if identifier == "volume_sustain" { return bridge!.getParameterToGUI(fromDSP:53) }
        if identifier == "volume_release" { return bridge!.getParameterToGUI(fromDSP:54) }
        if identifier == "master_volume" { return bridge!.getParameterToGUI(fromDSP:55) }
        if identifier == "mw_pgm_source" { return bridge!.getParameterToGUI(fromDSP:56) }
        if identifier == "mw_pgm_dest" { return bridge!.getParameterToGUI(fromDSP:57) }
        if identifier == "mw_pgm_shaping" { return bridge!.getParameterToGUI(fromDSP:58) }
        if identifier == "on_pgm_source" { return bridge!.getParameterToGUI(fromDSP:59) }
        if identifier == "on_pgm_dest" { return bridge!.getParameterToGUI(fromDSP:60) }
        if identifier == "on_pgm_shaping" { return bridge!.getParameterToGUI(fromDSP:61) }
        if identifier == "lp_poles" { return bridge!.getParameterToGUI(fromDSP:62) }
        if identifier == "hp_poles" { return bridge!.getParameterToGUI(fromDSP:63) }
        if identifier == "filter_circuit" { return bridge!.getParameterToGUI(fromDSP:64) }
        if identifier == "noise_circuit" { return bridge!.getParameterToGUI(fromDSP:65) }
        if identifier == "gate" { return bridge!.getParameterToGUI(fromDSP:66) }
        if identifier == "kb_mode" { return bridge!.getParameterToGUI(fromDSP:67) }
        if identifier == "osc2_freq_sensitivity" { return bridge!.getParameterToGUI(fromDSP:68) }
        if identifier == "osc3_freq_sensitivity" { return bridge!.getParameterToGUI(fromDSP:69) }
        if identifier == "glide_on" { return bridge!.getParameterToGUI(fromDSP:70) }
        if identifier == "release_on" { return bridge!.getParameterToGUI(fromDSP:71) }
        if identifier == "osc1_stretch" { return bridge!.getParameterToGUI(fromDSP:72) }
        if identifier == "osc2_stretch" { return bridge!.getParameterToGUI(fromDSP:73) }
        if identifier == "osc3_stretch" { return bridge!.getParameterToGUI(fromDSP:74) }
        if identifier == "drift_amount" { return bridge!.getParameterToGUI(fromDSP:75) }
        return 0
    }

    public func parser(_ parser: XMLParser, foundCharacters string: String) {
        if (deviceProductID != "com.blamsoft.Viking") {
            return
        }
        var trimmedString = string.trimmingCharacters(in: .whitespacesAndNewlines)
        if (curProperty != "" && trimmedString != "") {
            if (trimmedString == "true") {
                trimmedString = "1"
            }
            else if (trimmedString == "false") {
                trimmedString = "0"
            }
            var value = Float(trimmedString)
            if value == nil {
                NSLog("BlamVST: \(curProperty) is nil with value \(trimmedString)")
                return
            }

    		// env_mod is not set in some patches
	    	if (curProperty == "env_mod") {
		    	envModFound = true;
            }
		    // Removed items from RE
		    if (curProperty == "mw_source") {
    			if (value! > 4) {
    				value! -= 1;
                }     
            }
    		if (curProperty == "on_source") {
    			if (value! > 4) {
    				value! -= 1;
                }
            }
	    	if (curProperty == "mw_pgm_dest") {
	    		if (value! > 4) {
	    			value! -= 1;
                } 
            }
	    	if (curProperty == "on_pgm_dest") {
	    		if (value! > 4) {
				   value! -= 1;
                } 
            }
		    if (curProperty == "mw_pgm_shaping") {
		    	if (value! > 20) {
		    		value! -= 1;
                }
		    	if (value! > 6) {
		    		value! -= 2;
                }
            }
	    	if (curProperty == "on_pgm_shaping") {
		    	if (value! > 20) {
		    		value! -= 1;
                }
		    	if (value! > 6) {
		    		value! -= 2;
                }
            }

            // Set the parameter values
            if (curProperty == "pitch_range") {
                bridge!.setParameterToDSPFromGUI(PITCH_RANGE, value: value!/(24-1))
                bridge!.pitch_range = value!/(24-1)
            }
            if (curProperty == "pitch_bend") {
                bridge!.setParameterToDSPFromGUI(PITCH_BEND, value: value!)
                bridge!.pitch_bend = value!
            }
            if (curProperty == "mod_wheel") {
                bridge!.setParameterToDSPFromGUI(MOD_WHEEL, value: value!)
                bridge!.mod_wheel = value!
            }
            if (curProperty == "lfo_rate_normal") {
                bridge!.setParameterToDSPFromGUI(LFO_RATE_NORMAL, value: value!)
                bridge!.lfo_rate_normal = value!
            }
            if (curProperty == "lfo_rate_synced") {
                bridge!.setParameterToDSPFromGUI(LFO_RATE_SYNCED, value: value!/(20-1))
                bridge!.lfo_rate_synced = value!/(20-1)
            }
            if (curProperty == "lfo_sync") {
                bridge!.setParameterToDSPFromGUI(LFO_SYNC, value: value!/(4-1))
                bridge!.lfo_sync = value!/(4-1)
            }
            if (curProperty == "fine_tune") {
                bridge!.setParameterToDSPFromGUI(FINE_TUNE, value: value!)
                bridge!.fine_tune = value!
            }
            if (curProperty == "glide_rate") {
                bridge!.setParameterToDSPFromGUI(GLIDE_RATE, value: value!)
                bridge!.glide_rate = value!
            }
            if (curProperty == "mw_source") {
                bridge!.setParameterToDSPFromGUI(MW_SOURCE, value: value!/(5-1))
                bridge!.mw_source = value!/(5-1)
            }
            if (curProperty == "mw_destination") {
                bridge!.setParameterToDSPFromGUI(MW_DESTINATION, value: value!/(6-1))
                bridge!.mw_destination = value!/(6-1)
            }
            if (curProperty == "mw_shaping") {
                bridge!.setParameterToDSPFromGUI(MW_SHAPING, value: value!/(4-1))
                bridge!.mw_shaping = value!/(4-1)
            }
            if (curProperty == "mw_amount") {
                bridge!.setParameterToDSPFromGUI(MW_AMOUNT, value: value!)
                bridge!.mw_amount = value!
            }
            if (curProperty == "on_source") {
                bridge!.setParameterToDSPFromGUI(ON_SOURCE, value: value!/(5-1))
                bridge!.on_source = value!/(5-1)
            }
            if (curProperty == "on_destination") {
                bridge!.setParameterToDSPFromGUI(ON_DESTINATION, value: value!/(6-1))
                bridge!.on_destination = value!/(6-1)
            }
            if (curProperty == "on_shaping") {
                bridge!.setParameterToDSPFromGUI(ON_SHAPING, value: value!/(4-1))
                bridge!.on_shaping = value!/(4-1)
            }
            if (curProperty == "on_amount") {
                bridge!.setParameterToDSPFromGUI(ON_AMOUNT, value: value!)
                bridge!.on_amount = value!
            }
            if (curProperty == "osc1_octave") {
                bridge!.setParameterToDSPFromGUI(OSC1_OCTAVE, value: value!/(6-1))
                bridge!.osc1_octave = value!/(6-1)
            }
            if (curProperty == "osc1_wave") {
                bridge!.setParameterToDSPFromGUI(OSC1_WAVE, value: value!)
                bridge!.osc1_wave = value!
            }
            if (curProperty == "one_two_sync") {
                bridge!.setParameterToDSPFromGUI(ONE_TWO_SYNC, value: value!/(2-1))
                bridge!.one_two_sync = value!/(2-1)
            }
            if (curProperty == "osc2_freq_normal") {
                bridge!.setParameterToDSPFromGUI(OSC2_FREQ_NORMAL, value: value!)
                bridge!.osc2_freq_normal = value!
            }
            if (curProperty == "osc2_freq_sensitive") {
                bridge!.setParameterToDSPFromGUI(OSC2_FREQ_SENSITIVE, value: value!)
                bridge!.osc2_freq_sensitive = value!
            }
            if (curProperty == "osc2_freq_semitones") {
                bridge!.setParameterToDSPFromGUI(OSC2_FREQ_SEMITONES, value: (value! - -7)/14)
                bridge!.osc2_freq_semitones = (value! - -7)/14
            }
            if (curProperty == "osc2_octave") {
                bridge!.setParameterToDSPFromGUI(OSC2_OCTAVE, value: value!/(6-1))
                bridge!.osc2_octave = value!/(6-1)
            }
            if (curProperty == "osc2_wave") {
                bridge!.setParameterToDSPFromGUI(OSC2_WAVE, value: value!)
                bridge!.osc2_wave = value!
            }
            if (curProperty == "osc3_freq_normal") {
                bridge!.setParameterToDSPFromGUI(OSC3_FREQ_NORMAL, value: value!)
                bridge!.osc3_freq_normal = value!
            }
            if (curProperty == "osc3_freq_sensitive") {
                bridge!.setParameterToDSPFromGUI(OSC3_FREQ_SENSITIVE, value: value!)
                bridge!.osc3_freq_sensitive = value!
            }
            if (curProperty == "osc3_freq_semitones") {
                bridge!.setParameterToDSPFromGUI(OSC3_FREQ_SEMITONES, value: (value! - -7)/14)
                bridge!.osc3_freq_semitones = (value! - -7)/14
            }
            if (curProperty == "osc3_octave") {
                bridge!.setParameterToDSPFromGUI(OSC3_OCTAVE, value: value!/(6-1))
                bridge!.osc3_octave = value!/(6-1)
            }
            if (curProperty == "osc3_wave") {
                bridge!.setParameterToDSPFromGUI(OSC3_WAVE, value: value!)
                bridge!.osc3_wave = value!
            }
            if (curProperty == "three_one_fm") {
                bridge!.setParameterToDSPFromGUI(THREE_ONE_FM, value: value!/(2-1))
                bridge!.three_one_fm = value!/(2-1)
            }
            if (curProperty == "three_kb_control") {
                bridge!.setParameterToDSPFromGUI(THREE_KB_CONTROL, value: value!/(2-1))
                bridge!.three_kb_control = value!/(2-1)
            }
            if (curProperty == "three_frequency") {
                bridge!.setParameterToDSPFromGUI(THREE_FREQUENCY, value: value!/(2-1))
                bridge!.three_frequency = value!/(2-1)
            }
            if (curProperty == "osc1_mix") {
                bridge!.setParameterToDSPFromGUI(OSC1_MIX, value: value!)
                bridge!.osc1_mix = value!
            }
            if (curProperty == "osc1_on") {
                bridge!.setParameterToDSPFromGUI(OSC1_ON, value: value!/(2-1))
                bridge!.osc1_on = value!/(2-1)
            }
            if (curProperty == "osc2_mix") {
                bridge!.setParameterToDSPFromGUI(OSC2_MIX, value: value!)
                bridge!.osc2_mix = value!
            }
            if (curProperty == "osc2_on") {
                bridge!.setParameterToDSPFromGUI(OSC2_ON, value: value!/(2-1))
                bridge!.osc2_on = value!/(2-1)
            }
            if (curProperty == "osc3_mix") {
                bridge!.setParameterToDSPFromGUI(OSC3_MIX, value: value!)
                bridge!.osc3_mix = value!
            }
            if (curProperty == "osc3_on") {
                bridge!.setParameterToDSPFromGUI(OSC3_ON, value: value!/(2-1))
                bridge!.osc3_on = value!/(2-1)
            }
            if (curProperty == "noise_mix") {
                bridge!.setParameterToDSPFromGUI(NOISE_MIX, value: value!)
                bridge!.noise_mix = value!
            }
            if (curProperty == "noise_on") {
                bridge!.setParameterToDSPFromGUI(NOISE_ON, value: value!/(2-1))
                bridge!.noise_on = value!/(2-1)
            }
            if (curProperty == "cutoff") {
                bridge!.setParameterToDSPFromGUI(CUTOFF, value: value!)
                bridge!.cutoff = value!
            }
            if (curProperty == "spacing") {
                bridge!.setParameterToDSPFromGUI(SPACING, value: value!)
                bridge!.spacing = value!
            }
            if (curProperty == "resonance") {
                bridge!.setParameterToDSPFromGUI(RESONANCE, value: value!)
                bridge!.resonance = value!
            }
            if (curProperty == "resonance_compensation") {
                bridge!.setParameterToDSPFromGUI(RESONANCE_COMPENSATION, value: value!)
                bridge!.resonance_compensation = value!
            }
            if (curProperty == "kb_cont_amount") {
                bridge!.setParameterToDSPFromGUI(KB_CONT_AMOUNT, value: value!)
                bridge!.kb_cont_amount = value!
            }
            if (curProperty == "mode") {
                bridge!.setParameterToDSPFromGUI(MODE, value: value!/(2-1))
                bridge!.mode = value!/(2-1)
            }
            if (curProperty == "filter_attack") {
                bridge!.setParameterToDSPFromGUI(FILTER_ATTACK, value: value!)
                bridge!.filter_attack = value!
            }
            if (curProperty == "filter_decay") {
                bridge!.setParameterToDSPFromGUI(FILTER_DECAY, value: value!)
                bridge!.filter_decay = value!
            }
            if (curProperty == "filter_sustain") {
                bridge!.setParameterToDSPFromGUI(FILTER_SUSTAIN, value: value!)
                bridge!.filter_sustain = value!
            }
            if (curProperty == "filter_release") {
                bridge!.setParameterToDSPFromGUI(FILTER_RELEASE, value: value!)
                bridge!.filter_release = value!
            }
            if (curProperty == "filter_amount") {
                bridge!.setParameterToDSPFromGUI(FILTER_AMOUNT, value: value!)
                bridge!.filter_amount = value!
            }
            if (curProperty == "volume_attack") {
                bridge!.setParameterToDSPFromGUI(VOLUME_ATTACK, value: value!)
                bridge!.volume_attack = value!
            }
            if (curProperty == "volume_decay") {
                bridge!.setParameterToDSPFromGUI(VOLUME_DECAY, value: value!)
                bridge!.volume_decay = value!
            }
            if (curProperty == "volume_sustain") {
                bridge!.setParameterToDSPFromGUI(VOLUME_SUSTAIN, value: value!)
                bridge!.volume_sustain = value!
            }
            if (curProperty == "volume_release") {
                bridge!.setParameterToDSPFromGUI(VOLUME_RELEASE, value: value!)
                bridge!.volume_release = value!
            }
            if (curProperty == "master_volume") {
                bridge!.setParameterToDSPFromGUI(MASTER_VOLUME, value: value!)
                bridge!.master_volume = value!
            }
            if (curProperty == "mw_pgm_source") {
                bridge!.setParameterToDSPFromGUI(MW_PGM_SOURCE, value: value!/(15-1))
                bridge!.mw_pgm_source = value!/(15-1)
            }
            if (curProperty == "mw_pgm_dest") {
                bridge!.setParameterToDSPFromGUI(MW_PGM_DEST, value: value!/(9-1))
                bridge!.mw_pgm_dest = value!/(9-1)
            }
            if (curProperty == "mw_pgm_shaping") {
                bridge!.setParameterToDSPFromGUI(MW_PGM_SHAPING, value: value!/(36-1))
                bridge!.mw_pgm_shaping = value!/(36-1)
            }
            if (curProperty == "on_pgm_source") {
                bridge!.setParameterToDSPFromGUI(ON_PGM_SOURCE, value: value!/(15-1))
                bridge!.on_pgm_source = value!/(15-1)
            }
            if (curProperty == "on_pgm_dest") {
                bridge!.setParameterToDSPFromGUI(ON_PGM_DEST, value: value!/(9-1))
                bridge!.on_pgm_dest = value!/(9-1)
            }
            if (curProperty == "on_pgm_shaping") {
                bridge!.setParameterToDSPFromGUI(ON_PGM_SHAPING, value: value!/(36-1))
                bridge!.on_pgm_shaping = value!/(36-1)
            }
            if (curProperty == "lp_poles") {
                bridge!.setParameterToDSPFromGUI(LP_POLES, value: value!/(4-1))
                bridge!.lp_poles = value!/(4-1)
            }
            if (curProperty == "hp_poles") {
                bridge!.setParameterToDSPFromGUI(HP_POLES, value: value!/(4-1))
                bridge!.hp_poles = value!/(4-1)
            }
            if (curProperty == "filter_circuit") {
                bridge!.setParameterToDSPFromGUI(FILTER_CIRCUIT, value: value!/(6-1))
                bridge!.filter_circuit = value!/(6-1)
            }
            if (curProperty == "noise_circuit") {
                bridge!.setParameterToDSPFromGUI(NOISE_CIRCUIT, value: value!/(3-1))
                bridge!.noise_circuit = value!/(3-1)
            }
            if (curProperty == "gate") {
                bridge!.setParameterToDSPFromGUI(GATE, value: value!/(3-1))
                bridge!.gate = value!/(3-1)
            }
            if (curProperty == "kb_mode") {
                bridge!.setParameterToDSPFromGUI(KB_MODE, value: value!/(4-1))
                bridge!.kb_mode = value!/(4-1)
            }
            if (curProperty == "osc2_freq_sensitivity") {
                bridge!.setParameterToDSPFromGUI(OSC2_FREQ_SENSITIVITY, value: value!/(3-1))
                bridge!.osc2_freq_sensitivity = value!/(3-1)
            }
            if (curProperty == "osc3_freq_sensitivity") {
                bridge!.setParameterToDSPFromGUI(OSC3_FREQ_SENSITIVITY, value: value!/(3-1))
                bridge!.osc3_freq_sensitivity = value!/(3-1)
            }
            if (curProperty == "glide_on") {
                bridge!.setParameterToDSPFromGUI(GLIDE_ON, value: value!/(2-1))
                bridge!.glide_on = value!/(2-1)
            }
            if (curProperty == "release_on") {
                bridge!.setParameterToDSPFromGUI(RELEASE_ON, value: value!/(2-1))
                bridge!.release_on = value!/(2-1)
            }
            if (curProperty == "osc1_stretch") {
                bridge!.setParameterToDSPFromGUI(OSC1_STRETCH, value: value!)
                bridge!.osc1_stretch = value!
            }
            if (curProperty == "osc2_stretch") {
                bridge!.setParameterToDSPFromGUI(OSC2_STRETCH, value: value!)
                bridge!.osc2_stretch = value!
            }
            if (curProperty == "osc3_stretch") {
                bridge!.setParameterToDSPFromGUI(OSC3_STRETCH, value: value!)
                bridge!.osc3_stretch = value!
            }
            if (curProperty == "drift_amount") {
                bridge!.setParameterToDSPFromGUI(DRIFT_AMOUNT, value: (value! - 0)/127)
                bridge!.drift_amount = (value! - 0)/127
            }
        }
    }

    @objc public func initUI() -> Void {
        self.pitch_range_popup.layout()
        self.pitch_bend_knob.layout()
        self.mod_wheel_knob.layout()
        self.lfo_rate_normal_knob.layout()
        self.lfo_rate_synced_knob.layout()
        self.lfo_sync_knob.layout()
        self.fine_tune_knob.layout()
        self.glide_rate_knob.layout()
        self.mw_source_knob.layout()
        self.mw_destination_knob.layout()
        self.mw_shaping_knob.layout()
        self.mw_amount_knob.layout()
        self.on_source_knob.layout()
        self.on_destination_knob.layout()
        self.on_shaping_knob.layout()
        self.on_amount_knob.layout()
        self.osc1_octave_knob.layout()
        self.osc1_wave_knob.layout()
        self.one_two_sync_knob.layout()
        self.osc2_freq_normal_knob.layout()
        self.osc2_freq_sensitive_knob.layout()
        self.osc2_freq_semitones_knob.layout()
        self.osc2_octave_knob.layout()
        self.osc2_wave_knob.layout()
        self.osc3_freq_normal_knob.layout()
        self.osc3_freq_sensitive_knob.layout()
        self.osc3_freq_semitones_knob.layout()
        self.osc3_octave_knob.layout()
        self.osc3_wave_knob.layout()
        self.three_one_fm_knob.layout()
        self.three_kb_control_knob.layout()
        self.three_frequency_knob.layout()
        self.osc1_mix_knob.layout()
        self.osc1_on_knob.layout()
        self.osc2_mix_knob.layout()
        self.osc2_on_knob.layout()
        self.osc3_mix_knob.layout()
        self.osc3_on_knob.layout()
        self.noise_mix_knob.layout()
        self.noise_on_knob.layout()
        self.cutoff_knob.layout()
        self.spacing_knob.layout()
        self.resonance_knob.layout()
        self.kb_cont_amount_knob.layout()
        self.mode_knob.layout()
        self.filter_attack_knob.layout()
        self.filter_decay_knob.layout()
        self.filter_sustain_knob.layout()
        self.filter_release_knob.layout()
        self.filter_amount_knob.layout()
        self.volume_attack_knob.layout()
        self.volume_decay_knob.layout()
        self.volume_sustain_knob.layout()
        self.volume_release_knob.layout()
        self.master_volume_knob.layout()
        self.mw_pgm_source_popup.layout()
        self.mw_pgm_dest_popup.layout()
        self.mw_pgm_shaping_popup.layout()
        self.on_pgm_source_popup.layout()
        self.on_pgm_dest_popup.layout()
        self.on_pgm_shaping_popup.layout()
        self.lp_poles_popup.layout()
        self.hp_poles_popup.layout()
        self.filter_circuit_popup.layout()
        self.noise_circuit_popup.layout()
        self.gate_popup.layout()
        self.kb_mode_popup.layout()
        self.osc2_freq_sensitivity_knob.layout()
        self.osc3_freq_sensitivity_knob.layout()
        self.release_on_knob.layout()

        self.pitch_range_popup.UIName = "Pitch Bend Range"
        self.pitch_bend_knob.UIName = "Pitch Bend"
        self.mod_wheel_knob.UIName = "Mod Wheel"
        self.lfo_rate_normal_knob.UIName = "LFO Rate"
        self.lfo_rate_synced_knob.UIName = "LFO Rate Synced"
        self.lfo_sync_knob.UIName = "LFO Sync"
        self.fine_tune_knob.UIName = "Fine Tune"
        self.glide_rate_knob.UIName = "Glide Rate"
        self.mw_source_knob.UIName = "Mod Wheel Source"
        self.mw_destination_knob.UIName = "Mod Wheel Destination"
        self.mw_shaping_knob.UIName = "Mod Wheel Shaping"
        self.mw_amount_knob.UIName = "Mod Wheel Amount"
        self.on_source_knob.UIName = "On Source"
        self.on_destination_knob.UIName = "On Destination"
        self.on_shaping_knob.UIName = "On Shaping"
        self.on_amount_knob.UIName = "On Amount"
        self.osc1_octave_knob.UIName = "Osc 1 Octave"
        self.osc1_wave_knob.UIName = "Osc 1 Wave"
        self.one_two_sync_knob.UIName = "Osc 1 - Osc 2 Sync"
        self.osc2_freq_normal_knob.UIName = "Osc 2 Frequency"
        self.osc2_freq_sensitive_knob.UIName = "Osc 2 Frequency Fine"
        self.osc2_freq_semitones_knob.UIName = "Osc 2 Frequency Semi"
        self.osc2_octave_knob.UIName = "Osc 2 Octave"
        self.osc2_wave_knob.UIName = "Osc 2 Wave"
        self.osc3_freq_normal_knob.UIName = "Osc 3 Frequency"
        self.osc3_freq_sensitive_knob.UIName = "Osc 3 Frequency Fine"
        self.osc3_freq_semitones_knob.UIName = "Osc 3 Frequency Semi"
        self.osc3_octave_knob.UIName = "Osc 3 Octave"
        self.osc3_wave_knob.UIName = "Osc 3 Wave"
        self.three_one_fm_knob.UIName = "Osc 3 - Osc 1 FM"
        self.three_kb_control_knob.UIName = "Osc 3 KB Control"
        self.three_frequency_knob.UIName = "Osc 3 Frequency Range"
        self.osc1_mix_knob.UIName = "Osc 1 Volume"
        self.osc1_on_knob.UIName = "Osc 1 On"
        self.osc2_mix_knob.UIName = "Osc 2 Volume"
        self.osc2_on_knob.UIName = "Osc 2 On"
        self.osc3_mix_knob.UIName = "Osc 3 Volume"
        self.osc3_on_knob.UIName = "Osc 3 On"
        self.noise_mix_knob.UIName = "Noise Volume"
        self.noise_on_knob.UIName = "Noise On"
        self.cutoff_knob.UIName = "Cutoff"
        self.spacing_knob.UIName = "Spacing"
        self.resonance_knob.UIName = "Resonance"
        self.kb_cont_amount_knob.UIName = "Keyboard Control Amount"
        self.mode_knob.UIName = "Filter Mode"
        self.filter_attack_knob.UIName = "Filter Attack"
        self.filter_decay_knob.UIName = "Filter Decay"
        self.filter_sustain_knob.UIName = "Filter Sustain"
        self.filter_release_knob.UIName = "Filter Release"
        self.filter_amount_knob.UIName = "Amount to Filter"
        self.volume_attack_knob.UIName = "Volume Attack"
        self.volume_decay_knob.UIName = "Volume Decay"
        self.volume_sustain_knob.UIName = "Volume Sustain"
        self.volume_release_knob.UIName = "Volume Release"
        self.master_volume_knob.UIName = "Master Volume"
        self.mw_pgm_source_popup.UIName = "MW PGM Source"
        self.mw_pgm_dest_popup.UIName = "MW PGM Destination"
        self.mw_pgm_shaping_popup.UIName = "MW PGM Shaping"
        self.on_pgm_source_popup.UIName = "On PGM Source"
        self.on_pgm_dest_popup.UIName = "On PGM Destination"
        self.on_pgm_shaping_popup.UIName = "On PGM Shaping"
        self.lp_poles_popup.UIName = "Low Pass Poles"
        self.hp_poles_popup.UIName = "High Pass Poles"
        self.filter_circuit_popup.UIName = "Filter Circuit"
        self.noise_circuit_popup.UIName = "Noise Circuit"
        self.gate_popup.UIName = "Gate Source"
        self.kb_mode_popup.UIName = "Keyboard Mode"
        self.osc2_freq_sensitivity_knob.UIName = "Osc 2 Frequency Mode"
        self.osc3_freq_sensitivity_knob.UIName = "Osc 3 Frequency Mode"
        self.release_on_knob.UIName = "Release On"

        self.pitch_range_popup.itemNames = [
            "1",
            "2",
            "3",
            "4",
            "5",
            "6",
            "7",
            "8",
            "9",
            "10",
            "11",
            "12",
            "13",
            "14",
            "15",
            "16",
            "17",
            "18",
            "19",
            "20",
            "21",
            "22",
            "23",
            "24",
        ]
        self.mw_pgm_source_popup.itemNames = [
            "Off",
            "Constant",
            "-Constant",
            "Noise",
            "Filt Env",
            "-Filt Env",
            "S - F. Env",
            "F. Env - S",
            "Vol Env",
            "-Vol Env",
            "S - V. Env",
            "V. Env - S",
            "S+H Filt",
            "Osc 1",
            "Osc 2",
        ]
        self.mw_pgm_dest_popup.itemNames = [
            "LFO Rate",
            "Resonance",
            "Spacing",
            "Pan",
            "Osc 1 Amt",
            "Osc 2 Amt",
            "Osc 3 Amt",
            "Noise Amt",
            "Master Vol",
        ]
        self.mw_pgm_shaping_popup.itemNames = [
            "Off",
            "Constant",
            "PW",
            "MW",
            "Note",
            "LFO Rate",
            "Glide",
            "MW Amt",
            "On Amt",
            "On Bus",
            "1 Octave",
            "1 Wave",
            "2 Freq",
            "2 Octave",
            "2 Wave",
            "3 Freq",
            "3 Octave",
            "3 Wave",
            "Osc 1 Amt",
            "Osc 2 Amt",
            "Osc 3 Amt",
            "Noise Amt",
            "Cutoff",
            "Spacing",
            "Resonance",
            "KB Amt",
            "Filt Att",
            "Filt Dec",
            "Filt Sus",
            "Filt Rel",
            "Filt Amt",
            "Vol Att",
            "Vol Dec",
            "Vol Sus",
            "Vol Rel",
            "Master Vol",
        ]
        self.on_pgm_source_popup.itemNames = [
            "Off",
            "Constant",
            "-Constant",
            "Noise",
            "Filt Env",
            "-Filt Env",
            "S - F. Env",
            "F. Env - S",
            "Vol Env",
            "-Vol Env",
            "S - V. Env",
            "V. Env - S",
            "S+H Filt",
            "Osc 1",
            "Osc 2",
        ]
        self.on_pgm_dest_popup.itemNames = [
            "LFO Rate",
            "Resonance",
            "Spacing",
            "Pan",
            "Osc 1 Amt",
            "Osc 2 Amt",
            "Osc 3 Amt",
            "Noise Amt",
            "Master Vol",
        ]
        self.on_pgm_shaping_popup.itemNames = [
            "Off",
            "Constant",
            "PW",
            "MW",
            "Note",
            "LFO Rate",
            "Glide",
            "MW Amt",
            "MW Bus",
            "On Amt",
            "1 Octave",
            "1 Wave",
            "2 Freq",
            "2 Octave",
            "2 Wave",
            "3 Freq",
            "3 Octave",
            "3 Wave",
            "Osc 1 Amt",
            "Osc 2 Amt",
            "Osc 3 Amt",
            "Noise Amt",
            "Cutoff",
            "Spacing",
            "Resonance",
            "KB Amt",
            "Filt Att",
            "Filt Dec",
            "Filt Sus",
            "Filt Rel",
            "Filt Amt",
            "Vol Att",
            "Vol Dec",
            "Vol Sus",
            "Vol Rel",
            "Master Vol",
        ]
        self.lp_poles_popup.itemNames = [
            "1",
            "2",
            "3",
            "4",
        ]
        self.hp_poles_popup.itemNames = [
            "1",
            "2",
            "3",
            "4",
        ]
        self.filter_circuit_popup.itemNames = [
            "Standard",
            "HQ",
            "Bypass",
            "Drive I",
            "Drive II",
            "Drive III",
        ]
        self.noise_circuit_popup.itemNames = [
            "Classic",
            "White",
            "Pink",
        ]
        self.gate_popup.itemNames = [
            "Legato",
            "On",
            "Retrigger",
        ]
        self.kb_mode_popup.itemNames = [
            "Last",
            "Lowest",
            "Highest",
            "Single",
        ]

        self.pitch_range_popup.defaultItem = 11
        self.pitch_bend_knob.defaultValue = Float(0.5)
        self.lfo_rate_normal_knob.defaultValue = Float(0.25)
        self.lfo_rate_synced_knob.defaultValue = Float(6)/Float(20 - 1)
        self.fine_tune_knob.defaultValue = Float(0.5)
        self.mw_shaping_knob.defaultValue = Float(3)/Float(4 - 1)
        self.on_shaping_knob.defaultValue = Float(3)/Float(4 - 1)
        self.osc1_octave_knob.defaultValue = Float(2)/Float(6 - 1)
        self.osc2_freq_normal_knob.defaultValue = Float(0.5)
        self.osc2_freq_sensitive_knob.defaultValue = Float(0.5)
        self.osc2_octave_knob.defaultValue = Float(2)/Float(6 - 1)
        self.osc3_freq_normal_knob.defaultValue = Float(0.5)
        self.osc3_freq_sensitive_knob.defaultValue = Float(0.5)
        self.osc3_octave_knob.defaultValue = Float(2)/Float(6 - 1)
        self.osc1_mix_knob.defaultValue = Float(0.75)
        self.osc1_on_knob.defaultValue = Float(1)/Float(2 - 1)
        self.osc2_mix_knob.defaultValue = Float(0.75)
        self.osc3_mix_knob.defaultValue = Float(0.75)
        self.noise_mix_knob.defaultValue = Float(0.75)
        self.cutoff_knob.defaultValue = Float(0.75)
        self.spacing_knob.defaultValue = Float(0.5)
        self.kb_cont_amount_knob.defaultValue = Float(1.0)
        self.filter_sustain_knob.defaultValue = Float(1.0)
        self.filter_amount_knob.defaultValue = Float(0.5)
        self.volume_sustain_knob.defaultValue = Float(1.0)
        self.master_volume_knob.defaultValue = Float(0.75)
        self.mw_pgm_source_popup.defaultItem = 3
        self.mw_pgm_shaping_popup.defaultItem = 1
        self.on_pgm_source_popup.defaultItem = 3
        self.on_pgm_shaping_popup.defaultItem = 1
        self.lp_poles_popup.defaultItem = 3
        self.release_on_knob.defaultValue = Float(1)/Float(2 - 1)

        self.pitch_range_popup.selectedItem = 11
        self.pitch_bend_knob.knobValue = Float(0.5)
        self.lfo_rate_normal_knob.knobValue = Float(0.25)
        self.lfo_rate_synced_knob.knobValue = Float(6)/Float(20 - 1)
        self.fine_tune_knob.knobValue = Float(0.5)
        self.mw_shaping_knob.knobValue = Float(3)/Float(4 - 1)
        self.on_shaping_knob.knobValue = Float(3)/Float(4 - 1)
        self.osc1_octave_knob.knobValue = Float(2)/Float(6 - 1)
        self.osc2_freq_normal_knob.knobValue = Float(0.5)
        self.osc2_freq_sensitive_knob.knobValue = Float(0.5)
        self.osc2_octave_knob.knobValue = Float(2)/Float(6 - 1)
        self.osc3_freq_normal_knob.knobValue = Float(0.5)
        self.osc3_freq_sensitive_knob.knobValue = Float(0.5)
        self.osc3_octave_knob.knobValue = Float(2)/Float(6 - 1)
        self.osc1_mix_knob.knobValue = Float(0.75)
        self.osc1_on_knob.knobValue = Float(1)/Float(2 - 1)
        self.osc2_mix_knob.knobValue = Float(0.75)
        self.osc3_mix_knob.knobValue = Float(0.75)
        self.noise_mix_knob.knobValue = Float(0.75)
        self.cutoff_knob.knobValue = Float(0.75)
        self.spacing_knob.knobValue = Float(0.5)
        self.kb_cont_amount_knob.knobValue = Float(1.0)
        self.filter_sustain_knob.knobValue = Float(1.0)
        self.filter_amount_knob.knobValue = Float(0.5)
        self.volume_sustain_knob.knobValue = Float(1.0)
        self.master_volume_knob.knobValue = Float(0.75)
        self.mw_pgm_source_popup.selectedItem = 3
        self.mw_pgm_shaping_popup.selectedItem = 1
        self.on_pgm_source_popup.selectedItem = 3
        self.on_pgm_shaping_popup.selectedItem = 1
        self.lp_poles_popup.selectedItem = 3
        self.release_on_knob.knobValue = Float(1)/Float(2 - 1)
    }

    @objc public func initParameters() -> Void {
        addObserver(self, forKeyPath: #keyPath(bridge.currentPresetName), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.gate_led), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.pitch_range), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.pitch_bend), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.mod_wheel), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.lfo_rate_normal), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.lfo_rate_synced), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.lfo_sync), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.fine_tune), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.glide_rate), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.mw_source), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.mw_destination), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.mw_shaping), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.mw_amount), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.on_source), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.on_destination), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.on_shaping), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.on_amount), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.osc1_octave), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.osc1_wave), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.one_two_sync), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.osc2_freq_normal), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.osc2_freq_sensitive), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.osc2_freq_semitones), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.osc2_octave), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.osc2_wave), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.osc3_freq_normal), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.osc3_freq_sensitive), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.osc3_freq_semitones), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.osc3_octave), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.osc3_wave), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.three_one_fm), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.three_kb_control), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.three_frequency), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.osc1_mix), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.osc1_on), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.osc2_mix), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.osc2_on), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.osc3_mix), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.osc3_on), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.noise_mix), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.noise_on), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.cutoff), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.spacing), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.resonance), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.resonance_compensation), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.kb_cont_amount), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.mode), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.filter_attack), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.filter_decay), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.filter_sustain), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.filter_release), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.filter_amount), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.volume_attack), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.volume_decay), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.volume_sustain), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.volume_release), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.master_volume), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.mw_pgm_source), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.mw_pgm_dest), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.mw_pgm_shaping), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.on_pgm_source), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.on_pgm_dest), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.on_pgm_shaping), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.lp_poles), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.hp_poles), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.filter_circuit), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.noise_circuit), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.gate), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.kb_mode), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.osc2_freq_sensitivity), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.osc3_freq_sensitivity), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.glide_on), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.release_on), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.osc1_stretch), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.osc2_stretch), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.osc3_stretch), options: [.old, .new], context: nil)
        addObserver(self, forKeyPath: #keyPath(bridge.drift_amount), options: [.old, .new], context: nil)

        observeValue(forKeyPath: #keyPath(bridge.currentPresetName), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.pitch_range), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.pitch_bend), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.mod_wheel), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.lfo_rate_normal), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.lfo_rate_synced), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.lfo_sync), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.fine_tune), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.glide_rate), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.mw_source), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.mw_destination), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.mw_shaping), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.mw_amount), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.on_source), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.on_destination), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.on_shaping), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.on_amount), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.osc1_octave), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.osc1_wave), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.one_two_sync), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.osc2_freq_normal), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.osc2_freq_sensitive), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.osc2_freq_semitones), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.osc2_octave), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.osc2_wave), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.osc3_freq_normal), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.osc3_freq_sensitive), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.osc3_freq_semitones), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.osc3_octave), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.osc3_wave), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.three_one_fm), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.three_kb_control), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.three_frequency), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.osc1_mix), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.osc1_on), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.osc2_mix), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.osc2_on), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.osc3_mix), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.osc3_on), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.noise_mix), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.noise_on), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.cutoff), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.spacing), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.resonance), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.resonance_compensation), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.kb_cont_amount), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.mode), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.filter_attack), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.filter_decay), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.filter_sustain), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.filter_release), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.filter_amount), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.volume_attack), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.volume_decay), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.volume_sustain), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.volume_release), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.master_volume), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.mw_pgm_source), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.mw_pgm_dest), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.mw_pgm_shaping), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.on_pgm_source), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.on_pgm_dest), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.on_pgm_shaping), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.lp_poles), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.hp_poles), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.filter_circuit), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.noise_circuit), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.gate), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.kb_mode), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.osc2_freq_sensitivity), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.osc3_freq_sensitivity), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.glide_on), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.release_on), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.osc1_stretch), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.osc2_stretch), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.osc3_stretch), of: nil, change: nil, context: nil)
        observeValue(forKeyPath: #keyPath(bridge.drift_amount), of: nil, change: nil, context: nil)
    }

    @objc public func deinitParameters() -> Void {
        removeObserver(self, forKeyPath: #keyPath(bridge.currentPresetName))
        removeObserver(self, forKeyPath: #keyPath(bridge.gate_led))
        removeObserver(self, forKeyPath: #keyPath(bridge.pitch_range))
        removeObserver(self, forKeyPath: #keyPath(bridge.pitch_bend))
        removeObserver(self, forKeyPath: #keyPath(bridge.mod_wheel))
        removeObserver(self, forKeyPath: #keyPath(bridge.lfo_rate_normal))
        removeObserver(self, forKeyPath: #keyPath(bridge.lfo_rate_synced))
        removeObserver(self, forKeyPath: #keyPath(bridge.lfo_sync))
        removeObserver(self, forKeyPath: #keyPath(bridge.fine_tune))
        removeObserver(self, forKeyPath: #keyPath(bridge.glide_rate))
        removeObserver(self, forKeyPath: #keyPath(bridge.mw_source))
        removeObserver(self, forKeyPath: #keyPath(bridge.mw_destination))
        removeObserver(self, forKeyPath: #keyPath(bridge.mw_shaping))
        removeObserver(self, forKeyPath: #keyPath(bridge.mw_amount))
        removeObserver(self, forKeyPath: #keyPath(bridge.on_source))
        removeObserver(self, forKeyPath: #keyPath(bridge.on_destination))
        removeObserver(self, forKeyPath: #keyPath(bridge.on_shaping))
        removeObserver(self, forKeyPath: #keyPath(bridge.on_amount))
        removeObserver(self, forKeyPath: #keyPath(bridge.osc1_octave))
        removeObserver(self, forKeyPath: #keyPath(bridge.osc1_wave))
        removeObserver(self, forKeyPath: #keyPath(bridge.one_two_sync))
        removeObserver(self, forKeyPath: #keyPath(bridge.osc2_freq_normal))
        removeObserver(self, forKeyPath: #keyPath(bridge.osc2_freq_sensitive))
        removeObserver(self, forKeyPath: #keyPath(bridge.osc2_freq_semitones))
        removeObserver(self, forKeyPath: #keyPath(bridge.osc2_octave))
        removeObserver(self, forKeyPath: #keyPath(bridge.osc2_wave))
        removeObserver(self, forKeyPath: #keyPath(bridge.osc3_freq_normal))
        removeObserver(self, forKeyPath: #keyPath(bridge.osc3_freq_sensitive))
        removeObserver(self, forKeyPath: #keyPath(bridge.osc3_freq_semitones))
        removeObserver(self, forKeyPath: #keyPath(bridge.osc3_octave))
        removeObserver(self, forKeyPath: #keyPath(bridge.osc3_wave))
        removeObserver(self, forKeyPath: #keyPath(bridge.three_one_fm))
        removeObserver(self, forKeyPath: #keyPath(bridge.three_kb_control))
        removeObserver(self, forKeyPath: #keyPath(bridge.three_frequency))
        removeObserver(self, forKeyPath: #keyPath(bridge.osc1_mix))
        removeObserver(self, forKeyPath: #keyPath(bridge.osc1_on))
        removeObserver(self, forKeyPath: #keyPath(bridge.osc2_mix))
        removeObserver(self, forKeyPath: #keyPath(bridge.osc2_on))
        removeObserver(self, forKeyPath: #keyPath(bridge.osc3_mix))
        removeObserver(self, forKeyPath: #keyPath(bridge.osc3_on))
        removeObserver(self, forKeyPath: #keyPath(bridge.noise_mix))
        removeObserver(self, forKeyPath: #keyPath(bridge.noise_on))
        removeObserver(self, forKeyPath: #keyPath(bridge.cutoff))
        removeObserver(self, forKeyPath: #keyPath(bridge.spacing))
        removeObserver(self, forKeyPath: #keyPath(bridge.resonance))
        removeObserver(self, forKeyPath: #keyPath(bridge.resonance_compensation))
        removeObserver(self, forKeyPath: #keyPath(bridge.kb_cont_amount))
        removeObserver(self, forKeyPath: #keyPath(bridge.mode))
        removeObserver(self, forKeyPath: #keyPath(bridge.filter_attack))
        removeObserver(self, forKeyPath: #keyPath(bridge.filter_decay))
        removeObserver(self, forKeyPath: #keyPath(bridge.filter_sustain))
        removeObserver(self, forKeyPath: #keyPath(bridge.filter_release))
        removeObserver(self, forKeyPath: #keyPath(bridge.filter_amount))
        removeObserver(self, forKeyPath: #keyPath(bridge.volume_attack))
        removeObserver(self, forKeyPath: #keyPath(bridge.volume_decay))
        removeObserver(self, forKeyPath: #keyPath(bridge.volume_sustain))
        removeObserver(self, forKeyPath: #keyPath(bridge.volume_release))
        removeObserver(self, forKeyPath: #keyPath(bridge.master_volume))
        removeObserver(self, forKeyPath: #keyPath(bridge.mw_pgm_source))
        removeObserver(self, forKeyPath: #keyPath(bridge.mw_pgm_dest))
        removeObserver(self, forKeyPath: #keyPath(bridge.mw_pgm_shaping))
        removeObserver(self, forKeyPath: #keyPath(bridge.on_pgm_source))
        removeObserver(self, forKeyPath: #keyPath(bridge.on_pgm_dest))
        removeObserver(self, forKeyPath: #keyPath(bridge.on_pgm_shaping))
        removeObserver(self, forKeyPath: #keyPath(bridge.lp_poles))
        removeObserver(self, forKeyPath: #keyPath(bridge.hp_poles))
        removeObserver(self, forKeyPath: #keyPath(bridge.filter_circuit))
        removeObserver(self, forKeyPath: #keyPath(bridge.noise_circuit))
        removeObserver(self, forKeyPath: #keyPath(bridge.gate))
        removeObserver(self, forKeyPath: #keyPath(bridge.kb_mode))
        removeObserver(self, forKeyPath: #keyPath(bridge.osc2_freq_sensitivity))
        removeObserver(self, forKeyPath: #keyPath(bridge.osc3_freq_sensitivity))
        removeObserver(self, forKeyPath: #keyPath(bridge.glide_on))
        removeObserver(self, forKeyPath: #keyPath(bridge.release_on))
        removeObserver(self, forKeyPath: #keyPath(bridge.osc1_stretch))
        removeObserver(self, forKeyPath: #keyPath(bridge.osc2_stretch))
        removeObserver(self, forKeyPath: #keyPath(bridge.osc3_stretch))
        removeObserver(self, forKeyPath: #keyPath(bridge.drift_amount))
    }

    override public func observeValue(forKeyPath keyPath: String?, of object: Any?, change: [NSKeyValueChangeKey : Any]?, context: UnsafeMutableRawPointer?) {
        DispatchQueue.main.async {
            if self.bridge == nil { return }
            if keyPath == #keyPath(bridge.currentPresetName) {
                self.patchDisplay.stringValue = self.bridge!.currentPresetName
            }
            if keyPath == #keyPath(bridge.gate_led) {
                self.gate_led_image.isHidden = self.bridge!.gate_led != 10
            }
            if keyPath == #keyPath(bridge.pitch_range) {
                let value = Int(self.bridge!.pitch_range*(24-1) + 0.5)
                self.pitch_range_popup.selectedItem = value
            }
            if keyPath == #keyPath(bridge.pitch_bend) {
                let value = self.bridge!.pitch_bend*20 + -10
                self.pitch_bend_knob.displayText = String(format: "%.1f ", value)
                self.pitch_bend_knob.knobValue = self.bridge!.pitch_bend
            }
            if keyPath == #keyPath(bridge.mod_wheel) {
                let value = self.bridge!.mod_wheel*10 + 0
                self.mod_wheel_knob.displayText = String(format: "%.1f ", value)
                self.mod_wheel_knob.knobValue = self.bridge!.mod_wheel
            }
            if keyPath == #keyPath(bridge.lfo_rate_normal) {
                if (self.lfo_sync_knob.steppedValue == 0) {
                    let value = self.bridge!.lfo_rate_normal
                    self.lfo_rate_normal_knob.displayText = String(format: "%.1f Hz", 0.2*pow(2, 7.9657842846620870436109582884682*value))
                    self.lfo_rate_normal_knob.knobValue = value
                    self.lfo_rate_normal_knob.stepped = false
                    self.lfo_rate_normal_knob.UIName = "LFO Rate"
                    self.lfo_rate_normal_knob.needsDisplay = true
                }
                if (self.lfo_sync_knob.steppedValue == 1) {
                    let value = self.bridge!.lfo_rate_normal
                    self.lfo_rate_normal_knob.displayText = String(format: "%.1f Hz", 0.2*pow(2, 7.9657842846620870436109582884682*value))
                    self.lfo_rate_normal_knob.knobValue = value
                    self.lfo_rate_normal_knob.stepped = false
                    self.lfo_rate_normal_knob.UIName = "LFO Rate"
                    self.lfo_rate_normal_knob.needsDisplay = true
                }
                if (self.lfo_sync_knob.steppedValue == 2) {
                    let value = self.bridge!.lfo_rate_normal
                    self.lfo_rate_normal_knob.displayText = String(format: "%.1f Hz", 0.2*pow(2, 7.9657842846620870436109582884682*value))
                    self.lfo_rate_normal_knob.knobValue = value
                    self.lfo_rate_normal_knob.stepped = false
                    self.lfo_rate_normal_knob.UIName = "LFO Rate"
                    self.lfo_rate_normal_knob.needsDisplay = true
                }
            }
            if keyPath == #keyPath(bridge.lfo_rate_synced) {
                if (self.lfo_sync_knob.steppedValue == 3) {
                    let names: [String] = [
                        "16/4",
                        "12/4",
                        "8/4",
                        "7/4",
                        "3/2",
                        "5/4",
                        "4/4",
                        "3/4",
                        "1/2",
                        "3/8",
                        "1/4",
                        "3/16",
                        "1/8T",
                        "1/8",
                        "1/16T",
                        "1/16",
                        "1/32T",
                        "1/32",
                        "1/64",
                        "1/128",
                    ]
                    let value = Int(self.bridge!.lfo_rate_synced*(20-1) + 0.5)
                    self.lfo_rate_synced_knob.displayText = names[value]
                    self.lfo_rate_synced_knob.steppedValue = value
                    self.lfo_rate_synced_knob.knobValue = self.bridge!.lfo_rate_synced
                    self.lfo_rate_synced_knob.stepped = true
                    self.lfo_rate_synced_knob.UIName = "LFO Rate Synced"
                    self.lfo_rate_synced_knob.needsDisplay = true
                }
            }
            if keyPath == #keyPath(bridge.lfo_sync) {
                let names: [String] = [
                    "Free",
                    "Gate",
                    "KB",
                    "Sync",
                ]
                let value = Int(self.bridge!.lfo_sync*(4-1) + 0.5)
                self.lfo_sync_knob.displayText = names[value]
                self.lfo_sync_knob.steppedValue = value
                self.lfo_sync_knob.knobValue = self.bridge!.lfo_sync
            }
            if keyPath == #keyPath(bridge.fine_tune) {
                let value = self.bridge!.fine_tune*6 + -3
                self.fine_tune_knob.displayText = String(format: "%.2f ", value)
                self.fine_tune_knob.knobValue = self.bridge!.fine_tune
            }
            if keyPath == #keyPath(bridge.glide_rate) {
                let value = self.bridge!.glide_rate*10 + 0
                self.glide_rate_knob.displayText = String(format: "%.1f ", value)
                self.glide_rate_knob.knobValue = self.bridge!.glide_rate
            }
            if keyPath == #keyPath(bridge.mw_source) {
                let names: [String] = [
                    "Triangle",
                    "Square",
                    "OSC 3",
                    "S+H",
                    "Programmer",
                ]
                let value = Int(self.bridge!.mw_source*(5-1) + 0.5)
                self.mw_source_knob.displayText = names[value]
                self.mw_source_knob.steppedValue = value
                self.mw_source_knob.knobValue = self.bridge!.mw_source
            }
            if keyPath == #keyPath(bridge.mw_destination) {
                let names: [String] = [
                    "Pitch",
                    "OSC 2",
                    "OSC 3",
                    "Filter",
                    "Wave",
                    "Programmer",
                ]
                let value = Int(self.bridge!.mw_destination*(6-1) + 0.5)
                self.mw_destination_knob.displayText = names[value]
                self.mw_destination_knob.steppedValue = value
                self.mw_destination_knob.knobValue = self.bridge!.mw_destination
            }
            if keyPath == #keyPath(bridge.mw_shaping) {
                let names: [String] = [
                    "Filter Envelope",
                    "Velocity",
                    "Pressure",
                    "Programmer",
                ]
                let value = Int(self.bridge!.mw_shaping*(4-1) + 0.5)
                self.mw_shaping_knob.displayText = names[value]
                self.mw_shaping_knob.steppedValue = value
                self.mw_shaping_knob.knobValue = self.bridge!.mw_shaping
            }
            if keyPath == #keyPath(bridge.mw_amount) {
                let value = self.bridge!.mw_amount*10 + 0
                self.mw_amount_knob.displayText = String(format: "%.1f ", value)
                self.mw_amount_knob.knobValue = self.bridge!.mw_amount
            }
            if keyPath == #keyPath(bridge.on_source) {
                let names: [String] = [
                    "Triangle",
                    "Square",
                    "OSC 3",
                    "S+H",
                    "Programmer",
                ]
                let value = Int(self.bridge!.on_source*(5-1) + 0.5)
                self.on_source_knob.displayText = names[value]
                self.on_source_knob.steppedValue = value
                self.on_source_knob.knobValue = self.bridge!.on_source
            }
            if keyPath == #keyPath(bridge.on_destination) {
                let names: [String] = [
                    "Pitch",
                    "OSC 2",
                    "OSC 3",
                    "Filter",
                    "Wave",
                    "Programmer",
                ]
                let value = Int(self.bridge!.on_destination*(6-1) + 0.5)
                self.on_destination_knob.displayText = names[value]
                self.on_destination_knob.steppedValue = value
                self.on_destination_knob.knobValue = self.bridge!.on_destination
            }
            if keyPath == #keyPath(bridge.on_shaping) {
                let names: [String] = [
                    "Filter Envelope",
                    "Velocity",
                    "Pressure",
                    "Programmer",
                ]
                let value = Int(self.bridge!.on_shaping*(4-1) + 0.5)
                self.on_shaping_knob.displayText = names[value]
                self.on_shaping_knob.steppedValue = value
                self.on_shaping_knob.knobValue = self.bridge!.on_shaping
            }
            if keyPath == #keyPath(bridge.on_amount) {
                let value = self.bridge!.on_amount*10 + 0
                self.on_amount_knob.displayText = String(format: "%.1f ", value)
                self.on_amount_knob.knobValue = self.bridge!.on_amount
            }
            if keyPath == #keyPath(bridge.osc1_octave) {
                let names: [String] = [
                    "32'",
                    "16'",
                    "8'",
                    "4'",
                    "2'",
                    "1'",
                ]
                let value = Int(self.bridge!.osc1_octave*(6-1) + 0.5)
                self.osc1_octave_knob.displayText = names[value]
                self.osc1_octave_knob.steppedValue = value
                self.osc1_octave_knob.knobValue = self.bridge!.osc1_octave
            }
            if keyPath == #keyPath(bridge.osc1_wave) {
                let value = self.bridge!.osc1_wave*10 + 0
                self.osc1_wave_knob.displayText = String(format: "%.1f ", value)
                self.osc1_wave_knob.knobValue = self.bridge!.osc1_wave
            }
            if keyPath == #keyPath(bridge.one_two_sync) {
                let names: [String] = [
                    "Off",
                    "On",
                ]
                let value = Int(self.bridge!.one_two_sync*(2-1) + 0.5)
                self.one_two_sync_knob.displayText = names[value]
                self.one_two_sync_knob.steppedValue = value
                self.one_two_sync_knob.knobValue = self.bridge!.one_two_sync
            }
            if keyPath == #keyPath(bridge.osc2_freq_normal) {
                if (self.osc2_freq_sensitivity_knob.steppedValue == 0) {
                    let value = self.bridge!.osc2_freq_normal*14 + -7
                    self.osc2_freq_normal_knob.displayText = String(format: "%.1f semitones", value)
                    self.osc2_freq_normal_knob.knobValue = self.bridge!.osc2_freq_normal
                    self.osc2_freq_normal_knob.stepped = false
                    self.osc2_freq_normal_knob.UIName = "Osc 2 Frequency"
                    self.osc2_freq_normal_knob.needsDisplay = true
                }
            }
            if keyPath == #keyPath(bridge.osc2_freq_sensitive) {
                if (self.osc2_freq_sensitivity_knob.steppedValue == 1) {
                    let value = self.bridge!.osc2_freq_sensitive*1.4 + -0.7
                    self.osc2_freq_sensitive_knob.displayText = String(format: "%.2f semitones", value)
                    self.osc2_freq_sensitive_knob.knobValue = self.bridge!.osc2_freq_sensitive
                    self.osc2_freq_sensitive_knob.stepped = false
                    self.osc2_freq_sensitive_knob.UIName = "Osc 2 Frequency Fine"
                    self.osc2_freq_sensitive_knob.needsDisplay = true
                }
            }
            if keyPath == #keyPath(bridge.osc2_freq_semitones) {
                if (self.osc2_freq_sensitivity_knob.steppedValue == 2) {
                    let value = Int(self.bridge!.osc2_freq_semitones*14 + 0.5) + -7
                    self.osc2_freq_semitones_knob.steppedValue = Int(self.bridge!.osc2_freq_semitones*14 + 0.5)
                    self.osc2_freq_semitones_knob.displayText = String(format: "%d semitones", value)
                    self.osc2_freq_semitones_knob.knobValue = self.bridge!.osc2_freq_semitones
                    self.osc2_freq_semitones_knob.stepped = true
                    self.osc2_freq_semitones_knob.UIName = "Osc 2 Frequency Semi"
                    self.osc2_freq_semitones_knob.needsDisplay = true
                }
            }
            if keyPath == #keyPath(bridge.osc2_octave) {
                let names: [String] = [
                    "32'",
                    "16'",
                    "8'",
                    "4'",
                    "2'",
                    "1'",
                ]
                let value = Int(self.bridge!.osc2_octave*(6-1) + 0.5)
                self.osc2_octave_knob.displayText = names[value]
                self.osc2_octave_knob.steppedValue = value
                self.osc2_octave_knob.knobValue = self.bridge!.osc2_octave
            }
            if keyPath == #keyPath(bridge.osc2_wave) {
                let value = self.bridge!.osc2_wave*10 + 0
                self.osc2_wave_knob.displayText = String(format: "%.1f ", value)
                self.osc2_wave_knob.knobValue = self.bridge!.osc2_wave
            }
            if keyPath == #keyPath(bridge.osc3_freq_normal) {
                if (self.osc3_freq_sensitivity_knob.steppedValue == 0) {
                    let value = self.bridge!.osc3_freq_normal*14 + -7
                    self.osc3_freq_normal_knob.displayText = String(format: "%.1f semitones", value)
                    self.osc3_freq_normal_knob.knobValue = self.bridge!.osc3_freq_normal
                    self.osc3_freq_normal_knob.stepped = false
                    self.osc3_freq_normal_knob.UIName = "Osc 3 Frequency"
                    self.osc3_freq_normal_knob.needsDisplay = true
                }
            }
            if keyPath == #keyPath(bridge.osc3_freq_sensitive) {
                if (self.osc3_freq_sensitivity_knob.steppedValue == 1) {
                    let value = self.bridge!.osc3_freq_sensitive*1.4 + -0.7
                    self.osc3_freq_sensitive_knob.displayText = String(format: "%.2f semitones", value)
                    self.osc3_freq_sensitive_knob.knobValue = self.bridge!.osc3_freq_sensitive
                    self.osc3_freq_sensitive_knob.stepped = false
                    self.osc3_freq_sensitive_knob.UIName = "Osc 3 Frequency Fine"
                    self.osc3_freq_sensitive_knob.needsDisplay = true
                }
            }
            if keyPath == #keyPath(bridge.osc3_freq_semitones) {
                if (self.osc3_freq_sensitivity_knob.steppedValue == 2) {
                    let value = Int(self.bridge!.osc3_freq_semitones*14 + 0.5) + -7
                    self.osc3_freq_semitones_knob.steppedValue = Int(self.bridge!.osc3_freq_semitones*14 + 0.5)
                    self.osc3_freq_semitones_knob.displayText = String(format: "%d semitones", value)
                    self.osc3_freq_semitones_knob.knobValue = self.bridge!.osc3_freq_semitones
                    self.osc3_freq_semitones_knob.stepped = true
                    self.osc3_freq_semitones_knob.UIName = "Osc 3 Frequency Semi"
                    self.osc3_freq_semitones_knob.needsDisplay = true
                }
            }
            if keyPath == #keyPath(bridge.osc3_octave) {
                let names: [String] = [
                    "32'",
                    "16'",
                    "8'",
                    "4'",
                    "2'",
                    "1'",
                ]
                let value = Int(self.bridge!.osc3_octave*(6-1) + 0.5)
                self.osc3_octave_knob.displayText = names[value]
                self.osc3_octave_knob.steppedValue = value
                self.osc3_octave_knob.knobValue = self.bridge!.osc3_octave
            }
            if keyPath == #keyPath(bridge.osc3_wave) {
                let value = self.bridge!.osc3_wave*10 + 0
                self.osc3_wave_knob.displayText = String(format: "%.1f ", value)
                self.osc3_wave_knob.knobValue = self.bridge!.osc3_wave
            }
            if keyPath == #keyPath(bridge.three_one_fm) {
                let names: [String] = [
                    "Off",
                    "On",
                ]
                let value = Int(self.bridge!.three_one_fm*(2-1) + 0.5)
                self.three_one_fm_knob.displayText = names[value]
                self.three_one_fm_knob.steppedValue = value
                self.three_one_fm_knob.knobValue = self.bridge!.three_one_fm
            }
            if keyPath == #keyPath(bridge.three_kb_control) {
                let names: [String] = [
                    "On",
                    "Off",
                ]
                let value = Int(self.bridge!.three_kb_control*(2-1) + 0.5)
                self.three_kb_control_knob.displayText = names[value]
                self.three_kb_control_knob.steppedValue = value
                self.three_kb_control_knob.knobValue = self.bridge!.three_kb_control
            }
            if keyPath == #keyPath(bridge.three_frequency) {
                let names: [String] = [
                    "Hi",
                    "Lo",
                ]
                let value = Int(self.bridge!.three_frequency*(2-1) + 0.5)
                self.three_frequency_knob.displayText = names[value]
                self.three_frequency_knob.steppedValue = value
                self.three_frequency_knob.knobValue = self.bridge!.three_frequency
            }
            if keyPath == #keyPath(bridge.osc1_mix) {
                let value = self.bridge!.osc1_mix*10 + 0
                self.osc1_mix_knob.displayText = String(format: "%.1f ", value)
                self.osc1_mix_knob.knobValue = self.bridge!.osc1_mix
            }
            if keyPath == #keyPath(bridge.osc1_on) {
                let names: [String] = [
                    "Off",
                    "On",
                ]
                let value = Int(self.bridge!.osc1_on*(2-1) + 0.5)
                self.osc1_on_knob.displayText = names[value]
                self.osc1_on_knob.steppedValue = value
                self.osc1_on_knob.knobValue = self.bridge!.osc1_on
            }
            if keyPath == #keyPath(bridge.osc2_mix) {
                let value = self.bridge!.osc2_mix*10 + 0
                self.osc2_mix_knob.displayText = String(format: "%.1f ", value)
                self.osc2_mix_knob.knobValue = self.bridge!.osc2_mix
            }
            if keyPath == #keyPath(bridge.osc2_on) {
                let names: [String] = [
                    "Off",
                    "On",
                ]
                let value = Int(self.bridge!.osc2_on*(2-1) + 0.5)
                self.osc2_on_knob.displayText = names[value]
                self.osc2_on_knob.steppedValue = value
                self.osc2_on_knob.knobValue = self.bridge!.osc2_on
            }
            if keyPath == #keyPath(bridge.osc3_mix) {
                let value = self.bridge!.osc3_mix*10 + 0
                self.osc3_mix_knob.displayText = String(format: "%.1f ", value)
                self.osc3_mix_knob.knobValue = self.bridge!.osc3_mix
            }
            if keyPath == #keyPath(bridge.osc3_on) {
                let names: [String] = [
                    "Off",
                    "On",
                ]
                let value = Int(self.bridge!.osc3_on*(2-1) + 0.5)
                self.osc3_on_knob.displayText = names[value]
                self.osc3_on_knob.steppedValue = value
                self.osc3_on_knob.knobValue = self.bridge!.osc3_on
            }
            if keyPath == #keyPath(bridge.noise_mix) {
                let value = self.bridge!.noise_mix*10 + 0
                self.noise_mix_knob.displayText = String(format: "%.1f ", value)
                self.noise_mix_knob.knobValue = self.bridge!.noise_mix
            }
            if keyPath == #keyPath(bridge.noise_on) {
                let names: [String] = [
                    "Off",
                    "On",
                ]
                let value = Int(self.bridge!.noise_on*(2-1) + 0.5)
                self.noise_on_knob.displayText = names[value]
                self.noise_on_knob.steppedValue = value
                self.noise_on_knob.knobValue = self.bridge!.noise_on
            }
            if keyPath == #keyPath(bridge.cutoff) {
                let value = self.bridge!.cutoff
                self.cutoff_knob.displayText = String(format: "%.0f Hz", 20*pow(2, 9.2288186904958808771943778029266*value))
                self.cutoff_knob.knobValue = value
            }
            if keyPath == #keyPath(bridge.spacing) {
                let value = self.bridge!.spacing*6 + -3
                self.spacing_knob.displayText = String(format: "%.1f ", value)
                self.spacing_knob.knobValue = self.bridge!.spacing
            }
            if keyPath == #keyPath(bridge.resonance) {
                let value = self.bridge!.resonance*10 + 0
                self.resonance_knob.displayText = String(format: "%.1f ", value)
                self.resonance_knob.knobValue = self.bridge!.resonance
            }
            if keyPath == #keyPath(bridge.resonance_compensation) {
            }
            if keyPath == #keyPath(bridge.kb_cont_amount) {
                let value = self.bridge!.kb_cont_amount*10 + 0
                self.kb_cont_amount_knob.displayText = String(format: "%.1f ", value)
                self.kb_cont_amount_knob.knobValue = self.bridge!.kb_cont_amount
            }
            if keyPath == #keyPath(bridge.mode) {
                let names: [String] = [
                    "Dual LP",
                    "HP/LP",
                ]
                let value = Int(self.bridge!.mode*(2-1) + 0.5)
                self.mode_knob.displayText = names[value]
                self.mode_knob.steppedValue = value
                self.mode_knob.knobValue = self.bridge!.mode
            }
            if keyPath == #keyPath(bridge.filter_attack) {
                let value = self.bridge!.filter_attack
                self.filter_attack_knob.displayText = String(format: "%.3f s", pow(10, -3.0 + 4.0*value))
                self.filter_attack_knob.knobValue = value
            }
            if keyPath == #keyPath(bridge.filter_decay) {
                let value = self.bridge!.filter_decay
                self.filter_decay_knob.displayText = String(format: "%.3f s", pow(10, -3.0 + 4.0*value))
                self.filter_decay_knob.knobValue = value
            }
            if keyPath == #keyPath(bridge.filter_sustain) {
                let value = self.bridge!.filter_sustain*10 + 0
                self.filter_sustain_knob.displayText = String(format: "%.1f ", value)
                self.filter_sustain_knob.knobValue = self.bridge!.filter_sustain
            }
            if keyPath == #keyPath(bridge.filter_release) {
                let value = self.bridge!.filter_release
                self.filter_release_knob.displayText = String(format: "%.3f s", pow(10, -3.0 + 4.0*value))
                self.filter_release_knob.knobValue = value
            }
            if keyPath == #keyPath(bridge.filter_amount) {
                let value = self.bridge!.filter_amount*10 + -5
                self.filter_amount_knob.displayText = String(format: "%.1f ", value)
                self.filter_amount_knob.knobValue = self.bridge!.filter_amount
            }
            if keyPath == #keyPath(bridge.volume_attack) {
                let value = self.bridge!.volume_attack
                self.volume_attack_knob.displayText = String(format: "%.3f s", pow(10, -3.0 + 4.0*value))
                self.volume_attack_knob.knobValue = value
            }
            if keyPath == #keyPath(bridge.volume_decay) {
                let value = self.bridge!.volume_decay
                self.volume_decay_knob.displayText = String(format: "%.3f s", pow(10, -3.0 + 4.0*value))
                self.volume_decay_knob.knobValue = value
            }
            if keyPath == #keyPath(bridge.volume_sustain) {
                let value = self.bridge!.volume_sustain*10 + 0
                self.volume_sustain_knob.displayText = String(format: "%.1f ", value)
                self.volume_sustain_knob.knobValue = self.bridge!.volume_sustain
            }
            if keyPath == #keyPath(bridge.volume_release) {
                let value = self.bridge!.volume_release
                self.volume_release_knob.displayText = String(format: "%.3f s", pow(10, -3.0 + 4.0*value))
                self.volume_release_knob.knobValue = value
            }
            if keyPath == #keyPath(bridge.master_volume) {
                let value = self.bridge!.master_volume*10 + 0
                self.master_volume_knob.displayText = String(format: "%.1f ", value)
                self.master_volume_knob.knobValue = self.bridge!.master_volume
            }
            if keyPath == #keyPath(bridge.mw_pgm_source) {
                let value = Int(self.bridge!.mw_pgm_source*(15-1) + 0.5)
                self.mw_pgm_source_popup.selectedItem = value
            }
            if keyPath == #keyPath(bridge.mw_pgm_dest) {
                let value = Int(self.bridge!.mw_pgm_dest*(9-1) + 0.5)
                self.mw_pgm_dest_popup.selectedItem = value
            }
            if keyPath == #keyPath(bridge.mw_pgm_shaping) {
                let value = Int(self.bridge!.mw_pgm_shaping*(36-1) + 0.5)
                self.mw_pgm_shaping_popup.selectedItem = value
            }
            if keyPath == #keyPath(bridge.on_pgm_source) {
                let value = Int(self.bridge!.on_pgm_source*(15-1) + 0.5)
                self.on_pgm_source_popup.selectedItem = value
            }
            if keyPath == #keyPath(bridge.on_pgm_dest) {
                let value = Int(self.bridge!.on_pgm_dest*(9-1) + 0.5)
                self.on_pgm_dest_popup.selectedItem = value
            }
            if keyPath == #keyPath(bridge.on_pgm_shaping) {
                let value = Int(self.bridge!.on_pgm_shaping*(36-1) + 0.5)
                self.on_pgm_shaping_popup.selectedItem = value
            }
            if keyPath == #keyPath(bridge.lp_poles) {
                let value = Int(self.bridge!.lp_poles*(4-1) + 0.5)
                self.lp_poles_popup.selectedItem = value
            }
            if keyPath == #keyPath(bridge.hp_poles) {
                let value = Int(self.bridge!.hp_poles*(4-1) + 0.5)
                self.hp_poles_popup.selectedItem = value
            }
            if keyPath == #keyPath(bridge.filter_circuit) {
                let value = Int(self.bridge!.filter_circuit*(6-1) + 0.5)
                self.filter_circuit_popup.selectedItem = value
            }
            if keyPath == #keyPath(bridge.noise_circuit) {
                let value = Int(self.bridge!.noise_circuit*(3-1) + 0.5)
                self.noise_circuit_popup.selectedItem = value
            }
            if keyPath == #keyPath(bridge.gate) {
                let value = Int(self.bridge!.gate*(3-1) + 0.5)
                self.gate_popup.selectedItem = value
            }
            if keyPath == #keyPath(bridge.kb_mode) {
                let value = Int(self.bridge!.kb_mode*(4-1) + 0.5)
                self.kb_mode_popup.selectedItem = value
            }
            if keyPath == #keyPath(bridge.osc2_freq_sensitivity) {
                let names: [String] = [
                    "Normal",
                    "Fine",
                    "Semitones",
                ]
                let value = Int(self.bridge!.osc2_freq_sensitivity*(3-1) + 0.5)
                self.osc2_freq_sensitivity_knob.displayText = names[value]
                self.osc2_freq_sensitivity_knob.steppedValue = value
                self.osc2_freq_sensitivity_knob.knobValue = self.bridge!.osc2_freq_sensitivity
            }
            if keyPath == #keyPath(bridge.osc3_freq_sensitivity) {
                let names: [String] = [
                    "Normal",
                    "Fine",
                    "Semitones",
                ]
                let value = Int(self.bridge!.osc3_freq_sensitivity*(3-1) + 0.5)
                self.osc3_freq_sensitivity_knob.displayText = names[value]
                self.osc3_freq_sensitivity_knob.steppedValue = value
                self.osc3_freq_sensitivity_knob.knobValue = self.bridge!.osc3_freq_sensitivity
            }
            if keyPath == #keyPath(bridge.glide_on) {
            }
            if keyPath == #keyPath(bridge.release_on) {
                let names: [String] = [
                    "Off",
                    "On",
                ]
                let value = Int(self.bridge!.release_on*(2-1) + 0.5)
                self.release_on_knob.displayText = names[value]
                self.release_on_knob.steppedValue = value
                self.release_on_knob.knobValue = self.bridge!.release_on
            }
            if keyPath == #keyPath(bridge.osc1_stretch) {
            }
            if keyPath == #keyPath(bridge.osc2_stretch) {
            }
            if keyPath == #keyPath(bridge.osc3_stretch) {
            }
            if keyPath == #keyPath(bridge.drift_amount) {
            }
            // value_switches trigger updates
            if keyPath == #keyPath(bridge.lfo_sync) {
                self.observeValue(forKeyPath: #keyPath(bridge.lfo_rate_normal), of: nil, change: nil, context: nil)
            }
            if keyPath == #keyPath(bridge.lfo_sync) {
                self.observeValue(forKeyPath: #keyPath(bridge.lfo_rate_synced), of: nil, change: nil, context: nil)
            }
            if keyPath == #keyPath(bridge.osc2_freq_sensitivity) {
                self.observeValue(forKeyPath: #keyPath(bridge.osc2_freq_normal), of: nil, change: nil, context: nil)
            }
            if keyPath == #keyPath(bridge.osc2_freq_sensitivity) {
                self.observeValue(forKeyPath: #keyPath(bridge.osc2_freq_sensitive), of: nil, change: nil, context: nil)
            }
            if keyPath == #keyPath(bridge.osc2_freq_sensitivity) {
                self.observeValue(forKeyPath: #keyPath(bridge.osc2_freq_semitones), of: nil, change: nil, context: nil)
            }
            if keyPath == #keyPath(bridge.osc3_freq_sensitivity) {
                self.observeValue(forKeyPath: #keyPath(bridge.osc3_freq_normal), of: nil, change: nil, context: nil)
            }
            if keyPath == #keyPath(bridge.osc3_freq_sensitivity) {
                self.observeValue(forKeyPath: #keyPath(bridge.osc3_freq_sensitive), of: nil, change: nil, context: nil)
            }
            if keyPath == #keyPath(bridge.osc3_freq_sensitivity) {
                self.observeValue(forKeyPath: #keyPath(bridge.osc3_freq_semitones), of: nil, change: nil, context: nil)
            }
        }
    }

    @IBAction func pitch_range_changed(_ sender: Popup) {
        if sender.MIDILearn { bridge!.midiLearn(PITCH_RANGE); return }
        if sender.MIDIForget { bridge!.midiForget(PITCH_RANGE); return }
        if sender.beginEditing { bridge!.beginEditing(PITCH_RANGE) }
        if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.pitch_range)) }
        bridge!.setParameterToDSPFromGUI(PITCH_RANGE, value: Float(sender.selectedItem)/(24-1))
        bridge!.pitch_range = Float(sender.selectedItem)/(24-1)
        if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.pitch_range), options: [.old, .new], context: nil) }
        if sender.endEditing { bridge!.endEditing(PITCH_RANGE) }
    }
    
    @IBAction func pitch_bend_changed(_ sender: Knob) {
        if sender.MIDILearn { bridge!.midiLearn(PITCH_BEND); return }
        if sender.MIDIForget { bridge!.midiForget(PITCH_BEND); return }
        if sender.beginEditing { bridge!.beginEditing(PITCH_BEND) }
        if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.pitch_bend)) }
        bridge!.setParameterToDSPFromGUI(PITCH_BEND, value: sender.knobValue!)
        bridge!.pitch_bend = sender.knobValue!
        sender.displayText = String(format: "%.1f ", sender.knobValue!*20 + -10)
        if (sender.displayText == String(format: "%.1f ", -0.0)) {
            sender.displayText = String(format: "%.1f ", 0.0)
        }
        if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.pitch_bend), options: [.old, .new], context: nil) }
        if sender.endEditing { bridge!.endEditing(PITCH_BEND) }
    }

    @IBAction func mod_wheel_changed(_ sender: Knob) {
        if sender.MIDILearn { bridge!.midiLearn(MOD_WHEEL); return }
        if sender.MIDIForget { bridge!.midiForget(MOD_WHEEL); return }
        if sender.beginEditing { bridge!.beginEditing(MOD_WHEEL) }
        if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.mod_wheel)) }
        bridge!.setParameterToDSPFromGUI(MOD_WHEEL, value: sender.knobValue!)
        bridge!.mod_wheel = sender.knobValue!
        sender.displayText = String(format: "%.1f ", sender.knobValue!*10 + 0)
        if (sender.displayText == String(format: "%.1f ", -0.0)) {
            sender.displayText = String(format: "%.1f ", 0.0)
        }
        if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.mod_wheel), options: [.old, .new], context: nil) }
        if sender.endEditing { bridge!.endEditing(MOD_WHEEL) }
    }

    @IBAction func lfo_rate_normal_changed(_ sender: Knob) {
        if (self.lfo_sync_knob.steppedValue == 0) {
            if sender.MIDILearn { bridge!.midiLearn(LFO_RATE_NORMAL); return }
            if sender.MIDIForget { bridge!.midiForget(LFO_RATE_NORMAL); return }
            if sender.beginEditing { bridge!.beginEditing(LFO_RATE_NORMAL) }
            if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.lfo_rate_normal)) }
            bridge!.setParameterToDSPFromGUI(LFO_RATE_NORMAL, value: sender.knobValue!)
            bridge!.lfo_rate_normal = sender.knobValue!
            sender.displayText = String(format: "%.1f Hz", 0.2*pow(2, 7.9657842846620870436109582884682*sender.knobValue!))
            if (sender.displayText == String(format: "%.1f Hz", -0.0)) {
                sender.displayText = String(format: "%.1f Hz", 0.0)
            }
            if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.lfo_rate_normal), options: [.old, .new], context: nil) }
            if sender.endEditing { bridge!.endEditing(LFO_RATE_NORMAL) }
        }
        if (self.lfo_sync_knob.steppedValue == 1) {
            if sender.MIDILearn { bridge!.midiLearn(LFO_RATE_NORMAL); return }
            if sender.MIDIForget { bridge!.midiForget(LFO_RATE_NORMAL); return }
            if sender.beginEditing { bridge!.beginEditing(LFO_RATE_NORMAL) }
            if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.lfo_rate_normal)) }
            bridge!.setParameterToDSPFromGUI(LFO_RATE_NORMAL, value: sender.knobValue!)
            bridge!.lfo_rate_normal = sender.knobValue!
            sender.displayText = String(format: "%.1f Hz", 0.2*pow(2, 7.9657842846620870436109582884682*sender.knobValue!))
            if (sender.displayText == String(format: "%.1f Hz", -0.0)) {
                sender.displayText = String(format: "%.1f Hz", 0.0)
            }
            if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.lfo_rate_normal), options: [.old, .new], context: nil) }
            if sender.endEditing { bridge!.endEditing(LFO_RATE_NORMAL) }
        }
        if (self.lfo_sync_knob.steppedValue == 2) {
            if sender.MIDILearn { bridge!.midiLearn(LFO_RATE_NORMAL); return }
            if sender.MIDIForget { bridge!.midiForget(LFO_RATE_NORMAL); return }
            if sender.beginEditing { bridge!.beginEditing(LFO_RATE_NORMAL) }
            if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.lfo_rate_normal)) }
            bridge!.setParameterToDSPFromGUI(LFO_RATE_NORMAL, value: sender.knobValue!)
            bridge!.lfo_rate_normal = sender.knobValue!
            sender.displayText = String(format: "%.1f Hz", 0.2*pow(2, 7.9657842846620870436109582884682*sender.knobValue!))
            if (sender.displayText == String(format: "%.1f Hz", -0.0)) {
                sender.displayText = String(format: "%.1f Hz", 0.0)
            }
            if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.lfo_rate_normal), options: [.old, .new], context: nil) }
            if sender.endEditing { bridge!.endEditing(LFO_RATE_NORMAL) }
        }
    }
    
    @IBAction func lfo_rate_synced_changed(_ sender: Knob) {
        if (self.lfo_sync_knob.steppedValue == 3) {
            if sender.MIDILearn { bridge!.midiLearn(LFO_RATE_SYNCED); return }
            if sender.MIDIForget { bridge!.midiForget(LFO_RATE_SYNCED); return }
            if sender.beginEditing { bridge!.beginEditing(LFO_RATE_SYNCED) }
            if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.lfo_rate_synced)) }
            bridge!.setParameterToDSPFromGUI(LFO_RATE_SYNCED, value: Float(sender.steppedValue!)/(20-1))
            bridge!.lfo_rate_synced = Float(sender.steppedValue!)/(20-1)
            let names: [String] = [
                "16/4",
                "12/4",
                "8/4",
                "7/4",
                "3/2",
                "5/4",
                "4/4",
                "3/4",
                "1/2",
                "3/8",
                "1/4",
                "3/16",
                "1/8T",
                "1/8",
                "1/16T",
                "1/16",
                "1/32T",
                "1/32",
                "1/64",
                "1/128",
            ]
            sender.displayText = names[sender.steppedValue!]
            if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.lfo_rate_synced), options: [.old, .new], context: nil) }
            if sender.endEditing { bridge!.endEditing(LFO_RATE_SYNCED) }
        }
    }
    
    @IBAction func lfo_sync_changed(_ sender: Knob) {
        if sender.MIDILearn { bridge!.midiLearn(LFO_SYNC); return }
        if sender.MIDIForget { bridge!.midiForget(LFO_SYNC); return }
        if sender.beginEditing { bridge!.beginEditing(LFO_SYNC) }
        if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.lfo_sync)) }
        bridge!.setParameterToDSPFromGUI(LFO_SYNC, value: Float(sender.steppedValue!)/(4-1))
        bridge!.lfo_sync = Float(sender.steppedValue!)/(4-1)
        self.observeValue(forKeyPath: #keyPath(bridge.lfo_rate_normal), of: nil, change: nil, context: nil)
        self.observeValue(forKeyPath: #keyPath(bridge.lfo_rate_synced), of: nil, change: nil, context: nil)
        let names: [String] = [
            "Free",
            "Gate",
            "KB",
            "Sync",
        ]
        sender.displayText = names[sender.steppedValue!]
        if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.lfo_sync), options: [.old, .new], context: nil) }
        if sender.endEditing { bridge!.endEditing(LFO_SYNC) }
    }

    @IBAction func lfo_sync_switched_value_changed(_ sender: Knob) {
        if sender.beginEditing { bridge!.beginEditing(LFO_SYNC) }
        if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.lfo_sync)) }
        lfo_rate_normal_changed(sender)
        lfo_rate_synced_changed(sender)
        if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.lfo_sync), options: [.old, .new], context: nil) }
        if sender.endEditing { bridge!.endEditing(LFO_SYNC) }
    }
    
    @IBAction func fine_tune_changed(_ sender: Knob) {
        if sender.MIDILearn { bridge!.midiLearn(FINE_TUNE); return }
        if sender.MIDIForget { bridge!.midiForget(FINE_TUNE); return }
        if sender.beginEditing { bridge!.beginEditing(FINE_TUNE) }
        if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.fine_tune)) }
        bridge!.setParameterToDSPFromGUI(FINE_TUNE, value: sender.knobValue!)
        bridge!.fine_tune = sender.knobValue!
        sender.displayText = String(format: "%.2f ", sender.knobValue!*6 + -3)
        if (sender.displayText == String(format: "%.2f ", -0.0)) {
            sender.displayText = String(format: "%.2f ", 0.0)
        }
        if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.fine_tune), options: [.old, .new], context: nil) }
        if sender.endEditing { bridge!.endEditing(FINE_TUNE) }
    }

    @IBAction func glide_rate_changed(_ sender: Knob) {
        if sender.MIDILearn { bridge!.midiLearn(GLIDE_RATE); return }
        if sender.MIDIForget { bridge!.midiForget(GLIDE_RATE); return }
        if sender.beginEditing { bridge!.beginEditing(GLIDE_RATE) }
        if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.glide_rate)) }
        bridge!.setParameterToDSPFromGUI(GLIDE_RATE, value: sender.knobValue!)
        bridge!.glide_rate = sender.knobValue!
        sender.displayText = String(format: "%.1f ", sender.knobValue!*10 + 0)
        if (sender.displayText == String(format: "%.1f ", -0.0)) {
            sender.displayText = String(format: "%.1f ", 0.0)
        }
        if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.glide_rate), options: [.old, .new], context: nil) }
        if sender.endEditing { bridge!.endEditing(GLIDE_RATE) }
    }

    @IBAction func mw_source_changed(_ sender: Knob) {
        if sender.MIDILearn { bridge!.midiLearn(MW_SOURCE); return }
        if sender.MIDIForget { bridge!.midiForget(MW_SOURCE); return }
        if sender.beginEditing { bridge!.beginEditing(MW_SOURCE) }
        if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.mw_source)) }
        bridge!.setParameterToDSPFromGUI(MW_SOURCE, value: Float(sender.steppedValue!)/(5-1))
        bridge!.mw_source = Float(sender.steppedValue!)/(5-1)
        let names: [String] = [
            "Triangle",
            "Square",
            "OSC 3",
            "S+H",
            "Programmer",
        ]
        sender.displayText = names[sender.steppedValue!]
        if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.mw_source), options: [.old, .new], context: nil) }
        if sender.endEditing { bridge!.endEditing(MW_SOURCE) }
    }

    @IBAction func mw_destination_changed(_ sender: Knob) {
        if sender.MIDILearn { bridge!.midiLearn(MW_DESTINATION); return }
        if sender.MIDIForget { bridge!.midiForget(MW_DESTINATION); return }
        if sender.beginEditing { bridge!.beginEditing(MW_DESTINATION) }
        if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.mw_destination)) }
        bridge!.setParameterToDSPFromGUI(MW_DESTINATION, value: Float(sender.steppedValue!)/(6-1))
        bridge!.mw_destination = Float(sender.steppedValue!)/(6-1)
        let names: [String] = [
            "Pitch",
            "OSC 2",
            "OSC 3",
            "Filter",
            "Wave",
            "Programmer",
        ]
        sender.displayText = names[sender.steppedValue!]
        if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.mw_destination), options: [.old, .new], context: nil) }
        if sender.endEditing { bridge!.endEditing(MW_DESTINATION) }
    }

    @IBAction func mw_shaping_changed(_ sender: Knob) {
        if sender.MIDILearn { bridge!.midiLearn(MW_SHAPING); return }
        if sender.MIDIForget { bridge!.midiForget(MW_SHAPING); return }
        if sender.beginEditing { bridge!.beginEditing(MW_SHAPING) }
        if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.mw_shaping)) }
        bridge!.setParameterToDSPFromGUI(MW_SHAPING, value: Float(sender.steppedValue!)/(4-1))
        bridge!.mw_shaping = Float(sender.steppedValue!)/(4-1)
        let names: [String] = [
            "Filter Envelope",
            "Velocity",
            "Pressure",
            "Programmer",
        ]
        sender.displayText = names[sender.steppedValue!]
        if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.mw_shaping), options: [.old, .new], context: nil) }
        if sender.endEditing { bridge!.endEditing(MW_SHAPING) }
    }

    @IBAction func mw_amount_changed(_ sender: Knob) {
        if sender.MIDILearn { bridge!.midiLearn(MW_AMOUNT); return }
        if sender.MIDIForget { bridge!.midiForget(MW_AMOUNT); return }
        if sender.beginEditing { bridge!.beginEditing(MW_AMOUNT) }
        if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.mw_amount)) }
        bridge!.setParameterToDSPFromGUI(MW_AMOUNT, value: sender.knobValue!)
        bridge!.mw_amount = sender.knobValue!
        sender.displayText = String(format: "%.1f ", sender.knobValue!*10 + 0)
        if (sender.displayText == String(format: "%.1f ", -0.0)) {
            sender.displayText = String(format: "%.1f ", 0.0)
        }
        if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.mw_amount), options: [.old, .new], context: nil) }
        if sender.endEditing { bridge!.endEditing(MW_AMOUNT) }
    }

    @IBAction func on_source_changed(_ sender: Knob) {
        if sender.MIDILearn { bridge!.midiLearn(ON_SOURCE); return }
        if sender.MIDIForget { bridge!.midiForget(ON_SOURCE); return }
        if sender.beginEditing { bridge!.beginEditing(ON_SOURCE) }
        if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.on_source)) }
        bridge!.setParameterToDSPFromGUI(ON_SOURCE, value: Float(sender.steppedValue!)/(5-1))
        bridge!.on_source = Float(sender.steppedValue!)/(5-1)
        let names: [String] = [
            "Triangle",
            "Square",
            "OSC 3",
            "S+H",
            "Programmer",
        ]
        sender.displayText = names[sender.steppedValue!]
        if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.on_source), options: [.old, .new], context: nil) }
        if sender.endEditing { bridge!.endEditing(ON_SOURCE) }
    }

    @IBAction func on_destination_changed(_ sender: Knob) {
        if sender.MIDILearn { bridge!.midiLearn(ON_DESTINATION); return }
        if sender.MIDIForget { bridge!.midiForget(ON_DESTINATION); return }
        if sender.beginEditing { bridge!.beginEditing(ON_DESTINATION) }
        if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.on_destination)) }
        bridge!.setParameterToDSPFromGUI(ON_DESTINATION, value: Float(sender.steppedValue!)/(6-1))
        bridge!.on_destination = Float(sender.steppedValue!)/(6-1)
        let names: [String] = [
            "Pitch",
            "OSC 2",
            "OSC 3",
            "Filter",
            "Wave",
            "Programmer",
        ]
        sender.displayText = names[sender.steppedValue!]
        if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.on_destination), options: [.old, .new], context: nil) }
        if sender.endEditing { bridge!.endEditing(ON_DESTINATION) }
    }

    @IBAction func on_shaping_changed(_ sender: Knob) {
        if sender.MIDILearn { bridge!.midiLearn(ON_SHAPING); return }
        if sender.MIDIForget { bridge!.midiForget(ON_SHAPING); return }
        if sender.beginEditing { bridge!.beginEditing(ON_SHAPING) }
        if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.on_shaping)) }
        bridge!.setParameterToDSPFromGUI(ON_SHAPING, value: Float(sender.steppedValue!)/(4-1))
        bridge!.on_shaping = Float(sender.steppedValue!)/(4-1)
        let names: [String] = [
            "Filter Envelope",
            "Velocity",
            "Pressure",
            "Programmer",
        ]
        sender.displayText = names[sender.steppedValue!]
        if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.on_shaping), options: [.old, .new], context: nil) }
        if sender.endEditing { bridge!.endEditing(ON_SHAPING) }
    }

    @IBAction func on_amount_changed(_ sender: Knob) {
        if sender.MIDILearn { bridge!.midiLearn(ON_AMOUNT); return }
        if sender.MIDIForget { bridge!.midiForget(ON_AMOUNT); return }
        if sender.beginEditing { bridge!.beginEditing(ON_AMOUNT) }
        if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.on_amount)) }
        bridge!.setParameterToDSPFromGUI(ON_AMOUNT, value: sender.knobValue!)
        bridge!.on_amount = sender.knobValue!
        sender.displayText = String(format: "%.1f ", sender.knobValue!*10 + 0)
        if (sender.displayText == String(format: "%.1f ", -0.0)) {
            sender.displayText = String(format: "%.1f ", 0.0)
        }
        if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.on_amount), options: [.old, .new], context: nil) }
        if sender.endEditing { bridge!.endEditing(ON_AMOUNT) }
    }

    @IBAction func osc1_octave_changed(_ sender: Knob) {
        if sender.MIDILearn { bridge!.midiLearn(OSC1_OCTAVE); return }
        if sender.MIDIForget { bridge!.midiForget(OSC1_OCTAVE); return }
        if sender.beginEditing { bridge!.beginEditing(OSC1_OCTAVE) }
        if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.osc1_octave)) }
        bridge!.setParameterToDSPFromGUI(OSC1_OCTAVE, value: Float(sender.steppedValue!)/(6-1))
        bridge!.osc1_octave = Float(sender.steppedValue!)/(6-1)
        let names: [String] = [
            "32'",
            "16'",
            "8'",
            "4'",
            "2'",
            "1'",
        ]
        sender.displayText = names[sender.steppedValue!]
        if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.osc1_octave), options: [.old, .new], context: nil) }
        if sender.endEditing { bridge!.endEditing(OSC1_OCTAVE) }
    }

    @IBAction func osc1_wave_changed(_ sender: Knob) {
        if sender.MIDILearn { bridge!.midiLearn(OSC1_WAVE); return }
        if sender.MIDIForget { bridge!.midiForget(OSC1_WAVE); return }
        if sender.beginEditing { bridge!.beginEditing(OSC1_WAVE) }
        if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.osc1_wave)) }
        bridge!.setParameterToDSPFromGUI(OSC1_WAVE, value: sender.knobValue!)
        bridge!.osc1_wave = sender.knobValue!
        sender.displayText = String(format: "%.1f ", sender.knobValue!*10 + 0)
        if (sender.displayText == String(format: "%.1f ", -0.0)) {
            sender.displayText = String(format: "%.1f ", 0.0)
        }
        if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.osc1_wave), options: [.old, .new], context: nil) }
        if sender.endEditing { bridge!.endEditing(OSC1_WAVE) }
    }

    @IBAction func one_two_sync_changed(_ sender: Knob) {
        if sender.MIDILearn { bridge!.midiLearn(ONE_TWO_SYNC); return }
        if sender.MIDIForget { bridge!.midiForget(ONE_TWO_SYNC); return }
        if sender.beginEditing { bridge!.beginEditing(ONE_TWO_SYNC) }
        if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.one_two_sync)) }
        bridge!.setParameterToDSPFromGUI(ONE_TWO_SYNC, value: Float(sender.steppedValue!)/(2-1))
        bridge!.one_two_sync = Float(sender.steppedValue!)/(2-1)
        let names: [String] = [
            "Off",
            "On",
        ]
        sender.displayText = names[sender.steppedValue!]
        if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.one_two_sync), options: [.old, .new], context: nil) }
        if sender.endEditing { bridge!.endEditing(ONE_TWO_SYNC) }
    }

    @IBAction func osc2_freq_normal_changed(_ sender: Knob) {
        if (self.osc2_freq_sensitivity_knob.steppedValue == 0) {
            if sender.MIDILearn { bridge!.midiLearn(OSC2_FREQ_NORMAL); return }
            if sender.MIDIForget { bridge!.midiForget(OSC2_FREQ_NORMAL); return }
            if sender.beginEditing { bridge!.beginEditing(OSC2_FREQ_NORMAL) }
            if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.osc2_freq_normal)) }
            bridge!.setParameterToDSPFromGUI(OSC2_FREQ_NORMAL, value: sender.knobValue!)
            bridge!.osc2_freq_normal = sender.knobValue!
            sender.displayText = String(format: "%.1f semitones", sender.knobValue!*14 + -7)
            if (sender.displayText == String(format: "%.1f semitones", -0.0)) {
                sender.displayText = String(format: "%.1f semitones", 0.0)
            }
            if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.osc2_freq_normal), options: [.old, .new], context: nil) }
            if sender.endEditing { bridge!.endEditing(OSC2_FREQ_NORMAL) }
        }
    }
    
    @IBAction func osc2_freq_sensitive_changed(_ sender: Knob) {
        if (self.osc2_freq_sensitivity_knob.steppedValue == 1) {
            if sender.MIDILearn { bridge!.midiLearn(OSC2_FREQ_SENSITIVE); return }
            if sender.MIDIForget { bridge!.midiForget(OSC2_FREQ_SENSITIVE); return }
            if sender.beginEditing { bridge!.beginEditing(OSC2_FREQ_SENSITIVE) }
            if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.osc2_freq_sensitive)) }
            bridge!.setParameterToDSPFromGUI(OSC2_FREQ_SENSITIVE, value: sender.knobValue!)
            bridge!.osc2_freq_sensitive = sender.knobValue!
            sender.displayText = String(format: "%.2f semitones", sender.knobValue!*1.4 + -0.7)
            if (sender.displayText == String(format: "%.2f semitones", -0.0)) {
                sender.displayText = String(format: "%.2f semitones", 0.0)
            }
            if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.osc2_freq_sensitive), options: [.old, .new], context: nil) }
            if sender.endEditing { bridge!.endEditing(OSC2_FREQ_SENSITIVE) }
        }
    }
    
    @IBAction func osc2_freq_semitones_changed(_ sender: Knob) {
        if (self.osc2_freq_sensitivity_knob.steppedValue == 2) {
            if sender.MIDILearn { bridge!.midiLearn(OSC2_FREQ_SEMITONES); return }
            if sender.MIDIForget { bridge!.midiForget(OSC2_FREQ_SEMITONES); return }
            if sender.beginEditing { bridge!.beginEditing(OSC2_FREQ_SEMITONES) }
            if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.osc2_freq_semitones)) }
            bridge!.setParameterToDSPFromGUI(OSC2_FREQ_SEMITONES, value: sender.knobValue!)
            bridge!.osc2_freq_semitones = sender.knobValue!
            sender.displayText = String(format: "%d semitones", -7 + sender.steppedValue!)
            if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.osc2_freq_semitones), options: [.old, .new], context: nil) }
            if sender.endEditing { bridge!.endEditing(OSC2_FREQ_SEMITONES) }
        }
    }
    
    @IBAction func osc2_octave_changed(_ sender: Knob) {
        if sender.MIDILearn { bridge!.midiLearn(OSC2_OCTAVE); return }
        if sender.MIDIForget { bridge!.midiForget(OSC2_OCTAVE); return }
        if sender.beginEditing { bridge!.beginEditing(OSC2_OCTAVE) }
        if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.osc2_octave)) }
        bridge!.setParameterToDSPFromGUI(OSC2_OCTAVE, value: Float(sender.steppedValue!)/(6-1))
        bridge!.osc2_octave = Float(sender.steppedValue!)/(6-1)
        let names: [String] = [
            "32'",
            "16'",
            "8'",
            "4'",
            "2'",
            "1'",
        ]
        sender.displayText = names[sender.steppedValue!]
        if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.osc2_octave), options: [.old, .new], context: nil) }
        if sender.endEditing { bridge!.endEditing(OSC2_OCTAVE) }
    }

    @IBAction func osc2_wave_changed(_ sender: Knob) {
        if sender.MIDILearn { bridge!.midiLearn(OSC2_WAVE); return }
        if sender.MIDIForget { bridge!.midiForget(OSC2_WAVE); return }
        if sender.beginEditing { bridge!.beginEditing(OSC2_WAVE) }
        if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.osc2_wave)) }
        bridge!.setParameterToDSPFromGUI(OSC2_WAVE, value: sender.knobValue!)
        bridge!.osc2_wave = sender.knobValue!
        sender.displayText = String(format: "%.1f ", sender.knobValue!*10 + 0)
        if (sender.displayText == String(format: "%.1f ", -0.0)) {
            sender.displayText = String(format: "%.1f ", 0.0)
        }
        if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.osc2_wave), options: [.old, .new], context: nil) }
        if sender.endEditing { bridge!.endEditing(OSC2_WAVE) }
    }

    @IBAction func osc3_freq_normal_changed(_ sender: Knob) {
        if (self.osc3_freq_sensitivity_knob.steppedValue == 0) {
            if sender.MIDILearn { bridge!.midiLearn(OSC3_FREQ_NORMAL); return }
            if sender.MIDIForget { bridge!.midiForget(OSC3_FREQ_NORMAL); return }
            if sender.beginEditing { bridge!.beginEditing(OSC3_FREQ_NORMAL) }
            if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.osc3_freq_normal)) }
            bridge!.setParameterToDSPFromGUI(OSC3_FREQ_NORMAL, value: sender.knobValue!)
            bridge!.osc3_freq_normal = sender.knobValue!
            sender.displayText = String(format: "%.1f semitones", sender.knobValue!*14 + -7)
            if (sender.displayText == String(format: "%.1f semitones", -0.0)) {
                sender.displayText = String(format: "%.1f semitones", 0.0)
            }
            if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.osc3_freq_normal), options: [.old, .new], context: nil) }
            if sender.endEditing { bridge!.endEditing(OSC3_FREQ_NORMAL) }
        }
    }
    
    @IBAction func osc3_freq_sensitive_changed(_ sender: Knob) {
        if (self.osc3_freq_sensitivity_knob.steppedValue == 1) {
            if sender.MIDILearn { bridge!.midiLearn(OSC3_FREQ_SENSITIVE); return }
            if sender.MIDIForget { bridge!.midiForget(OSC3_FREQ_SENSITIVE); return }
            if sender.beginEditing { bridge!.beginEditing(OSC3_FREQ_SENSITIVE) }
            if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.osc3_freq_sensitive)) }
            bridge!.setParameterToDSPFromGUI(OSC3_FREQ_SENSITIVE, value: sender.knobValue!)
            bridge!.osc3_freq_sensitive = sender.knobValue!
            sender.displayText = String(format: "%.2f semitones", sender.knobValue!*1.4 + -0.7)
            if (sender.displayText == String(format: "%.2f semitones", -0.0)) {
                sender.displayText = String(format: "%.2f semitones", 0.0)
            }
            if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.osc3_freq_sensitive), options: [.old, .new], context: nil) }
            if sender.endEditing { bridge!.endEditing(OSC3_FREQ_SENSITIVE) }
        }
    }
    
    @IBAction func osc3_freq_semitones_changed(_ sender: Knob) {
        if (self.osc3_freq_sensitivity_knob.steppedValue == 2) {
            if sender.MIDILearn { bridge!.midiLearn(OSC3_FREQ_SEMITONES); return }
            if sender.MIDIForget { bridge!.midiForget(OSC3_FREQ_SEMITONES); return }
            if sender.beginEditing { bridge!.beginEditing(OSC3_FREQ_SEMITONES) }
            if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.osc3_freq_semitones)) }
            bridge!.setParameterToDSPFromGUI(OSC3_FREQ_SEMITONES, value: sender.knobValue!)
            bridge!.osc3_freq_semitones = sender.knobValue!
            sender.displayText = String(format: "%d semitones", -7 + sender.steppedValue!)
            if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.osc3_freq_semitones), options: [.old, .new], context: nil) }
            if sender.endEditing { bridge!.endEditing(OSC3_FREQ_SEMITONES) }
        }
    }
    
    @IBAction func osc3_octave_changed(_ sender: Knob) {
        if sender.MIDILearn { bridge!.midiLearn(OSC3_OCTAVE); return }
        if sender.MIDIForget { bridge!.midiForget(OSC3_OCTAVE); return }
        if sender.beginEditing { bridge!.beginEditing(OSC3_OCTAVE) }
        if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.osc3_octave)) }
        bridge!.setParameterToDSPFromGUI(OSC3_OCTAVE, value: Float(sender.steppedValue!)/(6-1))
        bridge!.osc3_octave = Float(sender.steppedValue!)/(6-1)
        let names: [String] = [
            "32'",
            "16'",
            "8'",
            "4'",
            "2'",
            "1'",
        ]
        sender.displayText = names[sender.steppedValue!]
        if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.osc3_octave), options: [.old, .new], context: nil) }
        if sender.endEditing { bridge!.endEditing(OSC3_OCTAVE) }
    }

    @IBAction func osc3_wave_changed(_ sender: Knob) {
        if sender.MIDILearn { bridge!.midiLearn(OSC3_WAVE); return }
        if sender.MIDIForget { bridge!.midiForget(OSC3_WAVE); return }
        if sender.beginEditing { bridge!.beginEditing(OSC3_WAVE) }
        if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.osc3_wave)) }
        bridge!.setParameterToDSPFromGUI(OSC3_WAVE, value: sender.knobValue!)
        bridge!.osc3_wave = sender.knobValue!
        sender.displayText = String(format: "%.1f ", sender.knobValue!*10 + 0)
        if (sender.displayText == String(format: "%.1f ", -0.0)) {
            sender.displayText = String(format: "%.1f ", 0.0)
        }
        if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.osc3_wave), options: [.old, .new], context: nil) }
        if sender.endEditing { bridge!.endEditing(OSC3_WAVE) }
    }

    @IBAction func three_one_fm_changed(_ sender: Knob) {
        if sender.MIDILearn { bridge!.midiLearn(THREE_ONE_FM); return }
        if sender.MIDIForget { bridge!.midiForget(THREE_ONE_FM); return }
        if sender.beginEditing { bridge!.beginEditing(THREE_ONE_FM) }
        if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.three_one_fm)) }
        bridge!.setParameterToDSPFromGUI(THREE_ONE_FM, value: Float(sender.steppedValue!)/(2-1))
        bridge!.three_one_fm = Float(sender.steppedValue!)/(2-1)
        let names: [String] = [
            "Off",
            "On",
        ]
        sender.displayText = names[sender.steppedValue!]
        if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.three_one_fm), options: [.old, .new], context: nil) }
        if sender.endEditing { bridge!.endEditing(THREE_ONE_FM) }
    }

    @IBAction func three_kb_control_changed(_ sender: Knob) {
        if sender.MIDILearn { bridge!.midiLearn(THREE_KB_CONTROL); return }
        if sender.MIDIForget { bridge!.midiForget(THREE_KB_CONTROL); return }
        if sender.beginEditing { bridge!.beginEditing(THREE_KB_CONTROL) }
        if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.three_kb_control)) }
        bridge!.setParameterToDSPFromGUI(THREE_KB_CONTROL, value: Float(sender.steppedValue!)/(2-1))
        bridge!.three_kb_control = Float(sender.steppedValue!)/(2-1)
        let names: [String] = [
            "On",
            "Off",
        ]
        sender.displayText = names[sender.steppedValue!]
        if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.three_kb_control), options: [.old, .new], context: nil) }
        if sender.endEditing { bridge!.endEditing(THREE_KB_CONTROL) }
    }

    @IBAction func three_frequency_changed(_ sender: Knob) {
        if sender.MIDILearn { bridge!.midiLearn(THREE_FREQUENCY); return }
        if sender.MIDIForget { bridge!.midiForget(THREE_FREQUENCY); return }
        if sender.beginEditing { bridge!.beginEditing(THREE_FREQUENCY) }
        if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.three_frequency)) }
        bridge!.setParameterToDSPFromGUI(THREE_FREQUENCY, value: Float(sender.steppedValue!)/(2-1))
        bridge!.three_frequency = Float(sender.steppedValue!)/(2-1)
        let names: [String] = [
            "Hi",
            "Lo",
        ]
        sender.displayText = names[sender.steppedValue!]
        if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.three_frequency), options: [.old, .new], context: nil) }
        if sender.endEditing { bridge!.endEditing(THREE_FREQUENCY) }
    }

    @IBAction func osc1_mix_changed(_ sender: Knob) {
        if sender.MIDILearn { bridge!.midiLearn(OSC1_MIX); return }
        if sender.MIDIForget { bridge!.midiForget(OSC1_MIX); return }
        if sender.beginEditing { bridge!.beginEditing(OSC1_MIX) }
        if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.osc1_mix)) }
        bridge!.setParameterToDSPFromGUI(OSC1_MIX, value: sender.knobValue!)
        bridge!.osc1_mix = sender.knobValue!
        sender.displayText = String(format: "%.1f ", sender.knobValue!*10 + 0)
        if (sender.displayText == String(format: "%.1f ", -0.0)) {
            sender.displayText = String(format: "%.1f ", 0.0)
        }
        if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.osc1_mix), options: [.old, .new], context: nil) }
        if sender.endEditing { bridge!.endEditing(OSC1_MIX) }
    }

    @IBAction func osc1_on_changed(_ sender: Knob) {
        if sender.MIDILearn { bridge!.midiLearn(OSC1_ON); return }
        if sender.MIDIForget { bridge!.midiForget(OSC1_ON); return }
        if sender.beginEditing { bridge!.beginEditing(OSC1_ON) }
        if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.osc1_on)) }
        bridge!.setParameterToDSPFromGUI(OSC1_ON, value: Float(sender.steppedValue!)/(2-1))
        bridge!.osc1_on = Float(sender.steppedValue!)/(2-1)
        let names: [String] = [
            "Off",
            "On",
        ]
        sender.displayText = names[sender.steppedValue!]
        if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.osc1_on), options: [.old, .new], context: nil) }
        if sender.endEditing { bridge!.endEditing(OSC1_ON) }
    }

    @IBAction func osc2_mix_changed(_ sender: Knob) {
        if sender.MIDILearn { bridge!.midiLearn(OSC2_MIX); return }
        if sender.MIDIForget { bridge!.midiForget(OSC2_MIX); return }
        if sender.beginEditing { bridge!.beginEditing(OSC2_MIX) }
        if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.osc2_mix)) }
        bridge!.setParameterToDSPFromGUI(OSC2_MIX, value: sender.knobValue!)
        bridge!.osc2_mix = sender.knobValue!
        sender.displayText = String(format: "%.1f ", sender.knobValue!*10 + 0)
        if (sender.displayText == String(format: "%.1f ", -0.0)) {
            sender.displayText = String(format: "%.1f ", 0.0)
        }
        if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.osc2_mix), options: [.old, .new], context: nil) }
        if sender.endEditing { bridge!.endEditing(OSC2_MIX) }
    }

    @IBAction func osc2_on_changed(_ sender: Knob) {
        if sender.MIDILearn { bridge!.midiLearn(OSC2_ON); return }
        if sender.MIDIForget { bridge!.midiForget(OSC2_ON); return }
        if sender.beginEditing { bridge!.beginEditing(OSC2_ON) }
        if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.osc2_on)) }
        bridge!.setParameterToDSPFromGUI(OSC2_ON, value: Float(sender.steppedValue!)/(2-1))
        bridge!.osc2_on = Float(sender.steppedValue!)/(2-1)
        let names: [String] = [
            "Off",
            "On",
        ]
        sender.displayText = names[sender.steppedValue!]
        if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.osc2_on), options: [.old, .new], context: nil) }
        if sender.endEditing { bridge!.endEditing(OSC2_ON) }
    }

    @IBAction func osc3_mix_changed(_ sender: Knob) {
        if sender.MIDILearn { bridge!.midiLearn(OSC3_MIX); return }
        if sender.MIDIForget { bridge!.midiForget(OSC3_MIX); return }
        if sender.beginEditing { bridge!.beginEditing(OSC3_MIX) }
        if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.osc3_mix)) }
        bridge!.setParameterToDSPFromGUI(OSC3_MIX, value: sender.knobValue!)
        bridge!.osc3_mix = sender.knobValue!
        sender.displayText = String(format: "%.1f ", sender.knobValue!*10 + 0)
        if (sender.displayText == String(format: "%.1f ", -0.0)) {
            sender.displayText = String(format: "%.1f ", 0.0)
        }
        if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.osc3_mix), options: [.old, .new], context: nil) }
        if sender.endEditing { bridge!.endEditing(OSC3_MIX) }
    }

    @IBAction func osc3_on_changed(_ sender: Knob) {
        if sender.MIDILearn { bridge!.midiLearn(OSC3_ON); return }
        if sender.MIDIForget { bridge!.midiForget(OSC3_ON); return }
        if sender.beginEditing { bridge!.beginEditing(OSC3_ON) }
        if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.osc3_on)) }
        bridge!.setParameterToDSPFromGUI(OSC3_ON, value: Float(sender.steppedValue!)/(2-1))
        bridge!.osc3_on = Float(sender.steppedValue!)/(2-1)
        let names: [String] = [
            "Off",
            "On",
        ]
        sender.displayText = names[sender.steppedValue!]
        if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.osc3_on), options: [.old, .new], context: nil) }
        if sender.endEditing { bridge!.endEditing(OSC3_ON) }
    }

    @IBAction func noise_mix_changed(_ sender: Knob) {
        if sender.MIDILearn { bridge!.midiLearn(NOISE_MIX); return }
        if sender.MIDIForget { bridge!.midiForget(NOISE_MIX); return }
        if sender.beginEditing { bridge!.beginEditing(NOISE_MIX) }
        if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.noise_mix)) }
        bridge!.setParameterToDSPFromGUI(NOISE_MIX, value: sender.knobValue!)
        bridge!.noise_mix = sender.knobValue!
        sender.displayText = String(format: "%.1f ", sender.knobValue!*10 + 0)
        if (sender.displayText == String(format: "%.1f ", -0.0)) {
            sender.displayText = String(format: "%.1f ", 0.0)
        }
        if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.noise_mix), options: [.old, .new], context: nil) }
        if sender.endEditing { bridge!.endEditing(NOISE_MIX) }
    }

    @IBAction func noise_on_changed(_ sender: Knob) {
        if sender.MIDILearn { bridge!.midiLearn(NOISE_ON); return }
        if sender.MIDIForget { bridge!.midiForget(NOISE_ON); return }
        if sender.beginEditing { bridge!.beginEditing(NOISE_ON) }
        if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.noise_on)) }
        bridge!.setParameterToDSPFromGUI(NOISE_ON, value: Float(sender.steppedValue!)/(2-1))
        bridge!.noise_on = Float(sender.steppedValue!)/(2-1)
        let names: [String] = [
            "Off",
            "On",
        ]
        sender.displayText = names[sender.steppedValue!]
        if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.noise_on), options: [.old, .new], context: nil) }
        if sender.endEditing { bridge!.endEditing(NOISE_ON) }
    }

    @IBAction func cutoff_changed(_ sender: Knob) {
        if sender.MIDILearn { bridge!.midiLearn(CUTOFF); return }
        if sender.MIDIForget { bridge!.midiForget(CUTOFF); return }
        if sender.beginEditing { bridge!.beginEditing(CUTOFF) }
        if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.cutoff)) }
        bridge!.setParameterToDSPFromGUI(CUTOFF, value: sender.knobValue!)
        bridge!.cutoff = sender.knobValue!
        sender.displayText = String(format: "%.0f Hz", 20*pow(2, 9.2288186904958808771943778029266*sender.knobValue!))
        if (sender.displayText == String(format: "%.0f Hz", -0.0)) {
            sender.displayText = String(format: "%.0f Hz", 0.0)
        }
        if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.cutoff), options: [.old, .new], context: nil) }
        if sender.endEditing { bridge!.endEditing(CUTOFF) }
    }

    @IBAction func spacing_changed(_ sender: Knob) {
        if sender.MIDILearn { bridge!.midiLearn(SPACING); return }
        if sender.MIDIForget { bridge!.midiForget(SPACING); return }
        if sender.beginEditing { bridge!.beginEditing(SPACING) }
        if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.spacing)) }
        bridge!.setParameterToDSPFromGUI(SPACING, value: sender.knobValue!)
        bridge!.spacing = sender.knobValue!
        sender.displayText = String(format: "%.1f ", sender.knobValue!*6 + -3)
        if (sender.displayText == String(format: "%.1f ", -0.0)) {
            sender.displayText = String(format: "%.1f ", 0.0)
        }
        if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.spacing), options: [.old, .new], context: nil) }
        if sender.endEditing { bridge!.endEditing(SPACING) }
    }

    @IBAction func resonance_changed(_ sender: Knob) {
        if sender.MIDILearn { bridge!.midiLearn(RESONANCE); return }
        if sender.MIDIForget { bridge!.midiForget(RESONANCE); return }
        if sender.beginEditing { bridge!.beginEditing(RESONANCE) }
        if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.resonance)) }
        bridge!.setParameterToDSPFromGUI(RESONANCE, value: sender.knobValue!)
        bridge!.resonance = sender.knobValue!
        sender.displayText = String(format: "%.1f ", sender.knobValue!*10 + 0)
        if (sender.displayText == String(format: "%.1f ", -0.0)) {
            sender.displayText = String(format: "%.1f ", 0.0)
        }
        if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.resonance), options: [.old, .new], context: nil) }
        if sender.endEditing { bridge!.endEditing(RESONANCE) }
    }

    @IBAction func kb_cont_amount_changed(_ sender: Knob) {
        if sender.MIDILearn { bridge!.midiLearn(KB_CONT_AMOUNT); return }
        if sender.MIDIForget { bridge!.midiForget(KB_CONT_AMOUNT); return }
        if sender.beginEditing { bridge!.beginEditing(KB_CONT_AMOUNT) }
        if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.kb_cont_amount)) }
        bridge!.setParameterToDSPFromGUI(KB_CONT_AMOUNT, value: sender.knobValue!)
        bridge!.kb_cont_amount = sender.knobValue!
        sender.displayText = String(format: "%.1f ", sender.knobValue!*10 + 0)
        if (sender.displayText == String(format: "%.1f ", -0.0)) {
            sender.displayText = String(format: "%.1f ", 0.0)
        }
        if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.kb_cont_amount), options: [.old, .new], context: nil) }
        if sender.endEditing { bridge!.endEditing(KB_CONT_AMOUNT) }
    }

    @IBAction func mode_changed(_ sender: Knob) {
        if sender.MIDILearn { bridge!.midiLearn(MODE); return }
        if sender.MIDIForget { bridge!.midiForget(MODE); return }
        if sender.beginEditing { bridge!.beginEditing(MODE) }
        if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.mode)) }
        bridge!.setParameterToDSPFromGUI(MODE, value: Float(sender.steppedValue!)/(2-1))
        bridge!.mode = Float(sender.steppedValue!)/(2-1)
        let names: [String] = [
            "Dual LP",
            "HP/LP",
        ]
        sender.displayText = names[sender.steppedValue!]
        if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.mode), options: [.old, .new], context: nil) }
        if sender.endEditing { bridge!.endEditing(MODE) }
    }

    @IBAction func filter_attack_changed(_ sender: Knob) {
        if sender.MIDILearn { bridge!.midiLearn(FILTER_ATTACK); return }
        if sender.MIDIForget { bridge!.midiForget(FILTER_ATTACK); return }
        if sender.beginEditing { bridge!.beginEditing(FILTER_ATTACK) }
        if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.filter_attack)) }
        bridge!.setParameterToDSPFromGUI(FILTER_ATTACK, value: sender.knobValue!)
        bridge!.filter_attack = sender.knobValue!
        sender.displayText = String(format: "%.3f s", pow(10, -3.0 + 4.0*sender.knobValue!))
        if (sender.displayText == String(format: "%.3f s", -0.0)) {
            sender.displayText = String(format: "%.3f s", 0.0)
        }
        if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.filter_attack), options: [.old, .new], context: nil) }
        if sender.endEditing { bridge!.endEditing(FILTER_ATTACK) }
    }

    @IBAction func filter_decay_changed(_ sender: Knob) {
        if sender.MIDILearn { bridge!.midiLearn(FILTER_DECAY); return }
        if sender.MIDIForget { bridge!.midiForget(FILTER_DECAY); return }
        if sender.beginEditing { bridge!.beginEditing(FILTER_DECAY) }
        if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.filter_decay)) }
        bridge!.setParameterToDSPFromGUI(FILTER_DECAY, value: sender.knobValue!)
        bridge!.filter_decay = sender.knobValue!
        sender.displayText = String(format: "%.3f s", pow(10, -3.0 + 4.0*sender.knobValue!))
        if (sender.displayText == String(format: "%.3f s", -0.0)) {
            sender.displayText = String(format: "%.3f s", 0.0)
        }
        if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.filter_decay), options: [.old, .new], context: nil) }
        if sender.endEditing { bridge!.endEditing(FILTER_DECAY) }
    }

    @IBAction func filter_sustain_changed(_ sender: Knob) {
        if sender.MIDILearn { bridge!.midiLearn(FILTER_SUSTAIN); return }
        if sender.MIDIForget { bridge!.midiForget(FILTER_SUSTAIN); return }
        if sender.beginEditing { bridge!.beginEditing(FILTER_SUSTAIN) }
        if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.filter_sustain)) }
        bridge!.setParameterToDSPFromGUI(FILTER_SUSTAIN, value: sender.knobValue!)
        bridge!.filter_sustain = sender.knobValue!
        sender.displayText = String(format: "%.1f ", sender.knobValue!*10 + 0)
        if (sender.displayText == String(format: "%.1f ", -0.0)) {
            sender.displayText = String(format: "%.1f ", 0.0)
        }
        if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.filter_sustain), options: [.old, .new], context: nil) }
        if sender.endEditing { bridge!.endEditing(FILTER_SUSTAIN) }
    }

    @IBAction func filter_release_changed(_ sender: Knob) {
        if sender.MIDILearn { bridge!.midiLearn(FILTER_RELEASE); return }
        if sender.MIDIForget { bridge!.midiForget(FILTER_RELEASE); return }
        if sender.beginEditing { bridge!.beginEditing(FILTER_RELEASE) }
        if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.filter_release)) }
        bridge!.setParameterToDSPFromGUI(FILTER_RELEASE, value: sender.knobValue!)
        bridge!.filter_release = sender.knobValue!
        sender.displayText = String(format: "%.3f s", pow(10, -3.0 + 4.0*sender.knobValue!))
        if (sender.displayText == String(format: "%.3f s", -0.0)) {
            sender.displayText = String(format: "%.3f s", 0.0)
        }
        if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.filter_release), options: [.old, .new], context: nil) }
        if sender.endEditing { bridge!.endEditing(FILTER_RELEASE) }
    }

    @IBAction func filter_amount_changed(_ sender: Knob) {
        if sender.MIDILearn { bridge!.midiLearn(FILTER_AMOUNT); return }
        if sender.MIDIForget { bridge!.midiForget(FILTER_AMOUNT); return }
        if sender.beginEditing { bridge!.beginEditing(FILTER_AMOUNT) }
        if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.filter_amount)) }
        bridge!.setParameterToDSPFromGUI(FILTER_AMOUNT, value: sender.knobValue!)
        bridge!.filter_amount = sender.knobValue!
        sender.displayText = String(format: "%.1f ", sender.knobValue!*10 + -5)
        if (sender.displayText == String(format: "%.1f ", -0.0)) {
            sender.displayText = String(format: "%.1f ", 0.0)
        }
        if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.filter_amount), options: [.old, .new], context: nil) }
        if sender.endEditing { bridge!.endEditing(FILTER_AMOUNT) }
    }

    @IBAction func volume_attack_changed(_ sender: Knob) {
        if sender.MIDILearn { bridge!.midiLearn(VOLUME_ATTACK); return }
        if sender.MIDIForget { bridge!.midiForget(VOLUME_ATTACK); return }
        if sender.beginEditing { bridge!.beginEditing(VOLUME_ATTACK) }
        if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.volume_attack)) }
        bridge!.setParameterToDSPFromGUI(VOLUME_ATTACK, value: sender.knobValue!)
        bridge!.volume_attack = sender.knobValue!
        sender.displayText = String(format: "%.3f s", pow(10, -3.0 + 4.0*sender.knobValue!))
        if (sender.displayText == String(format: "%.3f s", -0.0)) {
            sender.displayText = String(format: "%.3f s", 0.0)
        }
        if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.volume_attack), options: [.old, .new], context: nil) }
        if sender.endEditing { bridge!.endEditing(VOLUME_ATTACK) }
    }

    @IBAction func volume_decay_changed(_ sender: Knob) {
        if sender.MIDILearn { bridge!.midiLearn(VOLUME_DECAY); return }
        if sender.MIDIForget { bridge!.midiForget(VOLUME_DECAY); return }
        if sender.beginEditing { bridge!.beginEditing(VOLUME_DECAY) }
        if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.volume_decay)) }
        bridge!.setParameterToDSPFromGUI(VOLUME_DECAY, value: sender.knobValue!)
        bridge!.volume_decay = sender.knobValue!
        sender.displayText = String(format: "%.3f s", pow(10, -3.0 + 4.0*sender.knobValue!))
        if (sender.displayText == String(format: "%.3f s", -0.0)) {
            sender.displayText = String(format: "%.3f s", 0.0)
        }
        if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.volume_decay), options: [.old, .new], context: nil) }
        if sender.endEditing { bridge!.endEditing(VOLUME_DECAY) }
    }

    @IBAction func volume_sustain_changed(_ sender: Knob) {
        if sender.MIDILearn { bridge!.midiLearn(VOLUME_SUSTAIN); return }
        if sender.MIDIForget { bridge!.midiForget(VOLUME_SUSTAIN); return }
        if sender.beginEditing { bridge!.beginEditing(VOLUME_SUSTAIN) }
        if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.volume_sustain)) }
        bridge!.setParameterToDSPFromGUI(VOLUME_SUSTAIN, value: sender.knobValue!)
        bridge!.volume_sustain = sender.knobValue!
        sender.displayText = String(format: "%.1f ", sender.knobValue!*10 + 0)
        if (sender.displayText == String(format: "%.1f ", -0.0)) {
            sender.displayText = String(format: "%.1f ", 0.0)
        }
        if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.volume_sustain), options: [.old, .new], context: nil) }
        if sender.endEditing { bridge!.endEditing(VOLUME_SUSTAIN) }
    }

    @IBAction func volume_release_changed(_ sender: Knob) {
        if sender.MIDILearn { bridge!.midiLearn(VOLUME_RELEASE); return }
        if sender.MIDIForget { bridge!.midiForget(VOLUME_RELEASE); return }
        if sender.beginEditing { bridge!.beginEditing(VOLUME_RELEASE) }
        if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.volume_release)) }
        bridge!.setParameterToDSPFromGUI(VOLUME_RELEASE, value: sender.knobValue!)
        bridge!.volume_release = sender.knobValue!
        sender.displayText = String(format: "%.3f s", pow(10, -3.0 + 4.0*sender.knobValue!))
        if (sender.displayText == String(format: "%.3f s", -0.0)) {
            sender.displayText = String(format: "%.3f s", 0.0)
        }
        if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.volume_release), options: [.old, .new], context: nil) }
        if sender.endEditing { bridge!.endEditing(VOLUME_RELEASE) }
    }

    @IBAction func master_volume_changed(_ sender: Knob) {
        if sender.MIDILearn { bridge!.midiLearn(MASTER_VOLUME); return }
        if sender.MIDIForget { bridge!.midiForget(MASTER_VOLUME); return }
        if sender.beginEditing { bridge!.beginEditing(MASTER_VOLUME) }
        if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.master_volume)) }
        bridge!.setParameterToDSPFromGUI(MASTER_VOLUME, value: sender.knobValue!)
        bridge!.master_volume = sender.knobValue!
        sender.displayText = String(format: "%.1f ", sender.knobValue!*10 + 0)
        if (sender.displayText == String(format: "%.1f ", -0.0)) {
            sender.displayText = String(format: "%.1f ", 0.0)
        }
        if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.master_volume), options: [.old, .new], context: nil) }
        if sender.endEditing { bridge!.endEditing(MASTER_VOLUME) }
    }

    @IBAction func mw_pgm_source_changed(_ sender: Popup) {
        if sender.MIDILearn { bridge!.midiLearn(MW_PGM_SOURCE); return }
        if sender.MIDIForget { bridge!.midiForget(MW_PGM_SOURCE); return }
        if sender.beginEditing { bridge!.beginEditing(MW_PGM_SOURCE) }
        if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.mw_pgm_source)) }
        bridge!.setParameterToDSPFromGUI(MW_PGM_SOURCE, value: Float(sender.selectedItem)/(15-1))
        bridge!.mw_pgm_source = Float(sender.selectedItem)/(15-1)
        if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.mw_pgm_source), options: [.old, .new], context: nil) }
        if sender.endEditing { bridge!.endEditing(MW_PGM_SOURCE) }
    }
    
    @IBAction func mw_pgm_dest_changed(_ sender: Popup) {
        if sender.MIDILearn { bridge!.midiLearn(MW_PGM_DEST); return }
        if sender.MIDIForget { bridge!.midiForget(MW_PGM_DEST); return }
        if sender.beginEditing { bridge!.beginEditing(MW_PGM_DEST) }
        if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.mw_pgm_dest)) }
        bridge!.setParameterToDSPFromGUI(MW_PGM_DEST, value: Float(sender.selectedItem)/(9-1))
        bridge!.mw_pgm_dest = Float(sender.selectedItem)/(9-1)
        if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.mw_pgm_dest), options: [.old, .new], context: nil) }
        if sender.endEditing { bridge!.endEditing(MW_PGM_DEST) }
    }
    
    @IBAction func mw_pgm_shaping_changed(_ sender: Popup) {
        if sender.MIDILearn { bridge!.midiLearn(MW_PGM_SHAPING); return }
        if sender.MIDIForget { bridge!.midiForget(MW_PGM_SHAPING); return }
        if sender.beginEditing { bridge!.beginEditing(MW_PGM_SHAPING) }
        if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.mw_pgm_shaping)) }
        bridge!.setParameterToDSPFromGUI(MW_PGM_SHAPING, value: Float(sender.selectedItem)/(36-1))
        bridge!.mw_pgm_shaping = Float(sender.selectedItem)/(36-1)
        if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.mw_pgm_shaping), options: [.old, .new], context: nil) }
        if sender.endEditing { bridge!.endEditing(MW_PGM_SHAPING) }
    }
    
    @IBAction func on_pgm_source_changed(_ sender: Popup) {
        if sender.MIDILearn { bridge!.midiLearn(ON_PGM_SOURCE); return }
        if sender.MIDIForget { bridge!.midiForget(ON_PGM_SOURCE); return }
        if sender.beginEditing { bridge!.beginEditing(ON_PGM_SOURCE) }
        if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.on_pgm_source)) }
        bridge!.setParameterToDSPFromGUI(ON_PGM_SOURCE, value: Float(sender.selectedItem)/(15-1))
        bridge!.on_pgm_source = Float(sender.selectedItem)/(15-1)
        if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.on_pgm_source), options: [.old, .new], context: nil) }
        if sender.endEditing { bridge!.endEditing(ON_PGM_SOURCE) }
    }
    
    @IBAction func on_pgm_dest_changed(_ sender: Popup) {
        if sender.MIDILearn { bridge!.midiLearn(ON_PGM_DEST); return }
        if sender.MIDIForget { bridge!.midiForget(ON_PGM_DEST); return }
        if sender.beginEditing { bridge!.beginEditing(ON_PGM_DEST) }
        if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.on_pgm_dest)) }
        bridge!.setParameterToDSPFromGUI(ON_PGM_DEST, value: Float(sender.selectedItem)/(9-1))
        bridge!.on_pgm_dest = Float(sender.selectedItem)/(9-1)
        if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.on_pgm_dest), options: [.old, .new], context: nil) }
        if sender.endEditing { bridge!.endEditing(ON_PGM_DEST) }
    }
    
    @IBAction func on_pgm_shaping_changed(_ sender: Popup) {
        if sender.MIDILearn { bridge!.midiLearn(ON_PGM_SHAPING); return }
        if sender.MIDIForget { bridge!.midiForget(ON_PGM_SHAPING); return }
        if sender.beginEditing { bridge!.beginEditing(ON_PGM_SHAPING) }
        if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.on_pgm_shaping)) }
        bridge!.setParameterToDSPFromGUI(ON_PGM_SHAPING, value: Float(sender.selectedItem)/(36-1))
        bridge!.on_pgm_shaping = Float(sender.selectedItem)/(36-1)
        if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.on_pgm_shaping), options: [.old, .new], context: nil) }
        if sender.endEditing { bridge!.endEditing(ON_PGM_SHAPING) }
    }
    
    @IBAction func lp_poles_changed(_ sender: Popup) {
        if sender.MIDILearn { bridge!.midiLearn(LP_POLES); return }
        if sender.MIDIForget { bridge!.midiForget(LP_POLES); return }
        if sender.beginEditing { bridge!.beginEditing(LP_POLES) }
        if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.lp_poles)) }
        bridge!.setParameterToDSPFromGUI(LP_POLES, value: Float(sender.selectedItem)/(4-1))
        bridge!.lp_poles = Float(sender.selectedItem)/(4-1)
        if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.lp_poles), options: [.old, .new], context: nil) }
        if sender.endEditing { bridge!.endEditing(LP_POLES) }
    }
    
    @IBAction func hp_poles_changed(_ sender: Popup) {
        if sender.MIDILearn { bridge!.midiLearn(HP_POLES); return }
        if sender.MIDIForget { bridge!.midiForget(HP_POLES); return }
        if sender.beginEditing { bridge!.beginEditing(HP_POLES) }
        if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.hp_poles)) }
        bridge!.setParameterToDSPFromGUI(HP_POLES, value: Float(sender.selectedItem)/(4-1))
        bridge!.hp_poles = Float(sender.selectedItem)/(4-1)
        if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.hp_poles), options: [.old, .new], context: nil) }
        if sender.endEditing { bridge!.endEditing(HP_POLES) }
    }
    
    @IBAction func filter_circuit_changed(_ sender: Popup) {
        if sender.MIDILearn { bridge!.midiLearn(FILTER_CIRCUIT); return }
        if sender.MIDIForget { bridge!.midiForget(FILTER_CIRCUIT); return }
        if sender.beginEditing { bridge!.beginEditing(FILTER_CIRCUIT) }
        if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.filter_circuit)) }
        bridge!.setParameterToDSPFromGUI(FILTER_CIRCUIT, value: Float(sender.selectedItem)/(6-1))
        bridge!.filter_circuit = Float(sender.selectedItem)/(6-1)
        if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.filter_circuit), options: [.old, .new], context: nil) }
        if sender.endEditing { bridge!.endEditing(FILTER_CIRCUIT) }
    }
    
    @IBAction func noise_circuit_changed(_ sender: Popup) {
        if sender.MIDILearn { bridge!.midiLearn(NOISE_CIRCUIT); return }
        if sender.MIDIForget { bridge!.midiForget(NOISE_CIRCUIT); return }
        if sender.beginEditing { bridge!.beginEditing(NOISE_CIRCUIT) }
        if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.noise_circuit)) }
        bridge!.setParameterToDSPFromGUI(NOISE_CIRCUIT, value: Float(sender.selectedItem)/(3-1))
        bridge!.noise_circuit = Float(sender.selectedItem)/(3-1)
        if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.noise_circuit), options: [.old, .new], context: nil) }
        if sender.endEditing { bridge!.endEditing(NOISE_CIRCUIT) }
    }
    
    @IBAction func gate_changed(_ sender: Popup) {
        if sender.MIDILearn { bridge!.midiLearn(GATE); return }
        if sender.MIDIForget { bridge!.midiForget(GATE); return }
        if sender.beginEditing { bridge!.beginEditing(GATE) }
        if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.gate)) }
        bridge!.setParameterToDSPFromGUI(GATE, value: Float(sender.selectedItem)/(3-1))
        bridge!.gate = Float(sender.selectedItem)/(3-1)
        if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.gate), options: [.old, .new], context: nil) }
        if sender.endEditing { bridge!.endEditing(GATE) }
    }
    
    @IBAction func kb_mode_changed(_ sender: Popup) {
        if sender.MIDILearn { bridge!.midiLearn(KB_MODE); return }
        if sender.MIDIForget { bridge!.midiForget(KB_MODE); return }
        if sender.beginEditing { bridge!.beginEditing(KB_MODE) }
        if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.kb_mode)) }
        bridge!.setParameterToDSPFromGUI(KB_MODE, value: Float(sender.selectedItem)/(4-1))
        bridge!.kb_mode = Float(sender.selectedItem)/(4-1)
        if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.kb_mode), options: [.old, .new], context: nil) }
        if sender.endEditing { bridge!.endEditing(KB_MODE) }
    }
    
    @IBAction func osc2_freq_sensitivity_changed(_ sender: Knob) {
        if sender.MIDILearn { bridge!.midiLearn(OSC2_FREQ_SENSITIVITY); return }
        if sender.MIDIForget { bridge!.midiForget(OSC2_FREQ_SENSITIVITY); return }
        if sender.beginEditing { bridge!.beginEditing(OSC2_FREQ_SENSITIVITY) }
        if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.osc2_freq_sensitivity)) }
        bridge!.setParameterToDSPFromGUI(OSC2_FREQ_SENSITIVITY, value: Float(sender.steppedValue!)/(3-1))
        bridge!.osc2_freq_sensitivity = Float(sender.steppedValue!)/(3-1)
        self.observeValue(forKeyPath: #keyPath(bridge.osc2_freq_normal), of: nil, change: nil, context: nil)
        self.observeValue(forKeyPath: #keyPath(bridge.osc2_freq_sensitive), of: nil, change: nil, context: nil)
        self.observeValue(forKeyPath: #keyPath(bridge.osc2_freq_semitones), of: nil, change: nil, context: nil)
        let names: [String] = [
            "Normal",
            "Fine",
            "Semitones",
        ]
        sender.displayText = names[sender.steppedValue!]
        if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.osc2_freq_sensitivity), options: [.old, .new], context: nil) }
        if sender.endEditing { bridge!.endEditing(OSC2_FREQ_SENSITIVITY) }
    }

    @IBAction func osc2_freq_sensitivity_switched_value_changed(_ sender: Knob) {
        if sender.beginEditing { bridge!.beginEditing(OSC2_FREQ_SENSITIVITY) }
        if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.osc2_freq_sensitivity)) }
        osc2_freq_normal_changed(sender)
        osc2_freq_sensitive_changed(sender)
        osc2_freq_semitones_changed(sender)
        if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.osc2_freq_sensitivity), options: [.old, .new], context: nil) }
        if sender.endEditing { bridge!.endEditing(OSC2_FREQ_SENSITIVITY) }
    }
    
    @IBAction func osc3_freq_sensitivity_changed(_ sender: Knob) {
        if sender.MIDILearn { bridge!.midiLearn(OSC3_FREQ_SENSITIVITY); return }
        if sender.MIDIForget { bridge!.midiForget(OSC3_FREQ_SENSITIVITY); return }
        if sender.beginEditing { bridge!.beginEditing(OSC3_FREQ_SENSITIVITY) }
        if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.osc3_freq_sensitivity)) }
        bridge!.setParameterToDSPFromGUI(OSC3_FREQ_SENSITIVITY, value: Float(sender.steppedValue!)/(3-1))
        bridge!.osc3_freq_sensitivity = Float(sender.steppedValue!)/(3-1)
        self.observeValue(forKeyPath: #keyPath(bridge.osc3_freq_normal), of: nil, change: nil, context: nil)
        self.observeValue(forKeyPath: #keyPath(bridge.osc3_freq_sensitive), of: nil, change: nil, context: nil)
        self.observeValue(forKeyPath: #keyPath(bridge.osc3_freq_semitones), of: nil, change: nil, context: nil)
        let names: [String] = [
            "Normal",
            "Fine",
            "Semitones",
        ]
        sender.displayText = names[sender.steppedValue!]
        if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.osc3_freq_sensitivity), options: [.old, .new], context: nil) }
        if sender.endEditing { bridge!.endEditing(OSC3_FREQ_SENSITIVITY) }
    }

    @IBAction func osc3_freq_sensitivity_switched_value_changed(_ sender: Knob) {
        if sender.beginEditing { bridge!.beginEditing(OSC3_FREQ_SENSITIVITY) }
        if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.osc3_freq_sensitivity)) }
        osc3_freq_normal_changed(sender)
        osc3_freq_sensitive_changed(sender)
        osc3_freq_semitones_changed(sender)
        if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.osc3_freq_sensitivity), options: [.old, .new], context: nil) }
        if sender.endEditing { bridge!.endEditing(OSC3_FREQ_SENSITIVITY) }
    }
    
    @IBAction func release_on_changed(_ sender: Knob) {
        if sender.MIDILearn { bridge!.midiLearn(RELEASE_ON); return }
        if sender.MIDIForget { bridge!.midiForget(RELEASE_ON); return }
        if sender.beginEditing { bridge!.beginEditing(RELEASE_ON) }
        if sender.beginEditing { removeObserver(self, forKeyPath: #keyPath(bridge.release_on)) }
        bridge!.setParameterToDSPFromGUI(RELEASE_ON, value: Float(sender.steppedValue!)/(2-1))
        bridge!.release_on = Float(sender.steppedValue!)/(2-1)
        let names: [String] = [
            "Off",
            "On",
        ]
        sender.displayText = names[sender.steppedValue!]
        if sender.endEditing { addObserver(self, forKeyPath: #keyPath(bridge.release_on), options: [.old, .new], context: nil) }
        if sender.endEditing { bridge!.endEditing(RELEASE_ON) }
    }

    // UI Elements
    @IBOutlet weak var pitch_range_popup: Popup!
    @IBOutlet weak var pitch_bend_knob: Knob!
    @IBOutlet weak var mod_wheel_knob: Knob!
    @IBOutlet weak var lfo_rate_normal_knob: Knob!
    @IBOutlet weak var lfo_rate_synced_knob: Knob!
    @IBOutlet weak var lfo_sync_knob: Knob!
    @IBOutlet weak var fine_tune_knob: Knob!
    @IBOutlet weak var glide_rate_knob: Knob!
    @IBOutlet weak var mw_source_knob: Knob!
    @IBOutlet weak var mw_destination_knob: Knob!
    @IBOutlet weak var mw_shaping_knob: Knob!
    @IBOutlet weak var mw_amount_knob: Knob!
    @IBOutlet weak var on_source_knob: Knob!
    @IBOutlet weak var on_destination_knob: Knob!
    @IBOutlet weak var on_shaping_knob: Knob!
    @IBOutlet weak var on_amount_knob: Knob!
    @IBOutlet weak var osc1_octave_knob: Knob!
    @IBOutlet weak var osc1_wave_knob: Knob!
    @IBOutlet weak var one_two_sync_knob: Knob!
    @IBOutlet weak var osc2_freq_normal_knob: Knob!
    @IBOutlet weak var osc2_freq_sensitive_knob: Knob!
    @IBOutlet weak var osc2_freq_semitones_knob: Knob!
    @IBOutlet weak var osc2_octave_knob: Knob!
    @IBOutlet weak var osc2_wave_knob: Knob!
    @IBOutlet weak var osc3_freq_normal_knob: Knob!
    @IBOutlet weak var osc3_freq_sensitive_knob: Knob!
    @IBOutlet weak var osc3_freq_semitones_knob: Knob!
    @IBOutlet weak var osc3_octave_knob: Knob!
    @IBOutlet weak var osc3_wave_knob: Knob!
    @IBOutlet weak var three_one_fm_knob: Knob!
    @IBOutlet weak var three_kb_control_knob: Knob!
    @IBOutlet weak var three_frequency_knob: Knob!
    @IBOutlet weak var osc1_mix_knob: Knob!
    @IBOutlet weak var osc1_on_knob: Knob!
    @IBOutlet weak var osc2_mix_knob: Knob!
    @IBOutlet weak var osc2_on_knob: Knob!
    @IBOutlet weak var osc3_mix_knob: Knob!
    @IBOutlet weak var osc3_on_knob: Knob!
    @IBOutlet weak var noise_mix_knob: Knob!
    @IBOutlet weak var noise_on_knob: Knob!
    @IBOutlet weak var cutoff_knob: Knob!
    @IBOutlet weak var spacing_knob: Knob!
    @IBOutlet weak var resonance_knob: Knob!
    @IBOutlet weak var kb_cont_amount_knob: Knob!
    @IBOutlet weak var mode_knob: Knob!
    @IBOutlet weak var filter_attack_knob: Knob!
    @IBOutlet weak var filter_decay_knob: Knob!
    @IBOutlet weak var filter_sustain_knob: Knob!
    @IBOutlet weak var filter_release_knob: Knob!
    @IBOutlet weak var filter_amount_knob: Knob!
    @IBOutlet weak var volume_attack_knob: Knob!
    @IBOutlet weak var volume_decay_knob: Knob!
    @IBOutlet weak var volume_sustain_knob: Knob!
    @IBOutlet weak var volume_release_knob: Knob!
    @IBOutlet weak var master_volume_knob: Knob!
    @IBOutlet weak var mw_pgm_source_popup: Popup!
    @IBOutlet weak var mw_pgm_dest_popup: Popup!
    @IBOutlet weak var mw_pgm_shaping_popup: Popup!
    @IBOutlet weak var on_pgm_source_popup: Popup!
    @IBOutlet weak var on_pgm_dest_popup: Popup!
    @IBOutlet weak var on_pgm_shaping_popup: Popup!
    @IBOutlet weak var lp_poles_popup: Popup!
    @IBOutlet weak var hp_poles_popup: Popup!
    @IBOutlet weak var filter_circuit_popup: Popup!
    @IBOutlet weak var noise_circuit_popup: Popup!
    @IBOutlet weak var gate_popup: Popup!
    @IBOutlet weak var kb_mode_popup: Popup!
    @IBOutlet weak var osc2_freq_sensitivity_knob: Knob!
    @IBOutlet weak var osc3_freq_sensitivity_knob: Knob!
    @IBOutlet weak var release_on_knob: Knob!

    // %END_GENERATE%
    @IBOutlet weak var gate_led_image: NSImageView!
}
