//
//  Knob.swift
//  macOSAUInstrument
//
//  Created by Andrew John Best on 7/19/17.
//  Copyright © 2017 Blamsoft, Inc. All rights reserved.
//

import Cocoa
import AppKit

extension Int {
    func format(f: String) -> String {
        return String(format: "%\(f)d", self)
    }
}

extension Float {
    func format(f: String) -> String {
        return String(format: "%\(f)f", self)
    }
}

extension Double {
    func format(f: String) -> String {
        return String(format: "%\(f)f", self)
    }
}

@IBDesignable class Knob: NSControl {

    @IBInspectable var inverted:Bool = false
    @IBInspectable var numFrames:Int = 63
    @IBInspectable var knobMin:Float = -7.0
    @IBInspectable var knobMax:Float = 7.0
    var defaultValue:Float? = 0.0
    var knobValue:Float? = 0.0 {
        didSet {
            updateImage()
        }
    }
    @IBInspectable var stepped:Bool = false  {
        didSet {
            updateImage()
        }
    }
    @IBInspectable var numSteps:Int = 2
    @IBInspectable var knobSensitivity:Float = 0.005
    @IBInspectable var knobImage:NSImage? {
        didSet {
            myImageView.image = knobImage
        }
    }
    @IBInspectable var UIName:String! = "OSC1 Frequency"
    @IBInspectable var UIPrecision:Int = 1
    @IBInspectable var displayText:String? = ""
    @IBInspectable var releaseToCenter:Bool = false
    @IBInspectable var zeroSnap:Bool = false
    @IBInspectable var hysteresisAmount:Float = 0.3
    var steppedValue:Int? = 0 {
        didSet {
            updateImage()
        }
    }
    var steppedValuePrev:Int = 0
    var myView:NSView!
    var frameNum:Int = 0
    var prevLocation:NSPoint!
    var dragging:Bool = false
    var mouseInside:Bool = false
    var clockwiseHysteresis:Bool = false
    var counterClockwiseHysteresis:Bool = false
    var hysteresis:Float = 0.0
    
    var beginEditing: Bool = false
    var endEditing: Bool = false
    var MIDILearn: Bool = false
    var MIDIForget: Bool = false
    
    //let imageQueue = DispatchQueue(label: "com.blamsoft.image", qos: DispatchQoS.userInteractive)
    
    @IBOutlet weak var myImageView: NSImageView!
    @IBOutlet weak var myTextField: NSTextField!
    
    override init(frame: CGRect) {
        super.init(frame: frame)
        setup()
    }
    
    required init?(coder aDecoder: NSCoder) {
        super.init(coder: aDecoder)
        setup()
    }
    
    deinit {
        if let trackingArea = self.trackingArea {
            self.removeTrackingArea(trackingArea)
        }
        self.trackingArea = nil
    }
       
    func setup() {
        myView = loadViewFromNib()
        addSubview(myView)
    }
    
    func doLayout(interfaceBuilder: Bool) {
        /*
        // resize
        if (interfaceBuilder) {
            let imageWidth = knobImage.size.width
            let imageHeight = knobImage.size.height
            let ratio = self.frame.width/imageWidth
            let newImageWidth = ratio*imageWidth
            let newImageheight = ratio*imageHeight
            if (stepped) {
                frameNum = Int((Float(numFrames-1)*Float(steppedValue)/Float(numSteps-1)).rounded())
            }
            else {
                frameNum = Int((Float(numFrames-1)*knobValue).rounded())
            }
            let y = -newImageheight*CGFloat((numFrames - frameNum - 1))/CGFloat(numFrames)
            myImageView.image = self.resize(image: knobImage, w: newImageWidth, h: newImageheight)
            myImageView.frame = NSRect(x: 0, y: y, width: newImageWidth, height: newImageheight)
        }
        else {
            DispatchQueue.main.async {
                let imageWidth = self.knobImage.size.width
                let imageHeight = self.knobImage.size.height
                let ratio = self.frame.width/imageWidth
                let newImageWidth = ratio*imageWidth
                let newImageheight = ratio*imageHeight
                if (self.stepped) {
                    self.frameNum = Int((Float(self.numFrames-1)*Float(self.steppedValue)/Float(self.numSteps-1)).rounded())
                }
                else {
                    self.frameNum = Int((Float(self.numFrames-1)*self.knobValue).rounded())
                }
                let y = -newImageheight*CGFloat((self.numFrames - self.frameNum - 1))/CGFloat(self.numFrames)
                self.myImageView.image = self.resize(image: self.knobImage, w: newImageWidth, h: newImageheight)
                self.myImageView.frame = NSRect(x: 0, y: y, width: newImageWidth, height: newImageheight)
            }
        }
        */
        if (interfaceBuilder) {
            if stepped {
                frameNum = Int((Float(numFrames-1)*Float(steppedValue!)/Float(numSteps-1)).rounded())
            }
            else if (knobValue != nil) {
                frameNum = Int((Float(numFrames-1)*knobValue!).rounded())
            }
            if knobImage != nil {
                let y = -knobImage!.size.height*CGFloat((numFrames - frameNum - 1))/CGFloat(numFrames)
                myImageView.frame = NSRect(x: 0, y: y, width: knobImage!.size.width, height: knobImage!.size.height)
            }
        }
        else {
            DispatchQueue.main.async {
                if self.stepped {
                    self.frameNum = Int((Float(self.numFrames-1)*Float(self.steppedValue!)/Float(self.numSteps-1)).rounded())
                }
                else if (self.knobValue != nil) {
                    self.frameNum = Int((Float(self.numFrames-1)*self.knobValue!).rounded())
                }
                if self.knobImage != nil {
                    let y = -self.knobImage!.size.height*CGFloat((self.numFrames - self.frameNum - 1))/CGFloat(self.numFrames)
                    self.myImageView.frame = NSRect(x: 0, y: y, width: self.knobImage!.size.width, height: self.knobImage!.size.height)
                }
            }
        }
        
        //myView.layer?.backgroundColor = CGColor(red: 0, green: 0, blue: 255, alpha: 1)
    }
    
    override func prepareForInterfaceBuilder() {
        doLayout(interfaceBuilder: true)
    }
    
    override func layout() {
        super.layout()
        doLayout(interfaceBuilder: false)
    }
    
    func resize(image: NSImage, w: CGFloat, h: CGFloat) -> NSImage {
        let destSize = NSMakeSize(CGFloat(w), CGFloat(h))
        let newImage = NSImage(size: destSize)
        newImage.lockFocus()
        image.draw(in: NSMakeRect(0, 0, destSize.width, destSize.height), from: NSMakeRect(0, 0, image.size.width, image.size.height), operation: NSCompositingOperation.sourceOver, fraction: CGFloat(1))
        newImage.unlockFocus()
        newImage.size = destSize
        return NSImage(data: newImage.tiffRepresentation!)!
    }
    
    func showTooltip() {
        let origin = self.convert(self.frame.origin, to: self.superview)
        let point = NSPoint(x: origin.x/2 + 20, y: origin.y/2 - 22)
        var stringValue = "\(self.UIName!): \(self.knobValue!.format(f: ".\(self.UIPrecision)"))"
        if (self.displayText! != "") {
            stringValue = "\(self.UIName!): \(self.displayText!)"
        }
        (self.superview as! MainView).showTooltip(location: point, text: stringValue);
    }
    
    func hideTooltip() {
        (superview as! MainView).hideTooltip();
    }
    
    func updateImage() {
        //imageQueue.async {
        //DispatchQueue.main.async {
            //NSLog("BlamVST: \(myView.frame.width) \(myView.frame.height)")
            if self.stepped {
                self.frameNum = Int((Float(self.numFrames-1)*Float(self.steppedValue!)/Float(self.numSteps-1)).rounded())
            }
            else {
                self.frameNum = Int((Float(self.numFrames-1)*self.knobValue!).rounded())
            }
            var displayFrameNum = self.frameNum
            if (self.inverted) {
                displayFrameNum = self.numFrames - 1 - self.frameNum
            }
            let imageWidth = (self.myImageView.image?.size.width)!
            let imageHeight = (self.myImageView.image?.size.height)!
            let y = -imageHeight*CGFloat((self.numFrames - displayFrameNum - 1))/CGFloat(self.numFrames)
            self.myImageView.frame = NSRect(x: 0, y: y, width: imageWidth, height: imageHeight)
            self.needsDisplay = true
        //}
    }
    
    func loadViewFromNib() -> NSView {
        let bundle = Bundle(for: type(of: self))
        var topLevelObjects: NSArray? = NSArray()
        bundle.loadNibNamed("Knob", owner: self, topLevelObjects: &topLevelObjects)
        let views = topLevelObjects?.filter { $0 is NSView }
        return views?[0] as! NSView
    }
    
    private var trackingArea: NSTrackingArea?
    
    override func updateTrackingAreas() {
        if let trackingArea = self.trackingArea {
            self.removeTrackingArea(trackingArea)
        }
        let options: NSTrackingArea.Options = [NSTrackingArea.Options.mouseEnteredAndExited, NSTrackingArea.Options.activeAlways]
        self.trackingArea = NSTrackingArea(rect: self.bounds, options: options, owner: self, userInfo: nil)
        self.addTrackingArea(self.trackingArea!)
    }
    
    override func mouseEntered(with event: NSEvent) {
        super.mouseEntered(with: event)
        showTooltip()
        mouseInside = true
        //self.window?.makeKey()
    }
    
    override func mouseExited(with event: NSEvent) {
        super.mouseExited(with: event)
        if (!dragging) {
            hideTooltip()
        }
        mouseInside = false
    }
    
    override func mouseDown(with event: NSEvent) {
        super.mouseDown(with: event)
        let location = event.locationInWindow
        prevLocation = location
        if NSEvent.modifierFlags.contains(NSEvent.ModifierFlags.command) {
            knobValue = defaultValue
            steppedValue = Int((knobValue!*Float(numSteps-1)).rounded())
            //NSLog("BlamVST: action")
        }
        beginEditing = true
        sendAction(action, to: target)
        beginEditing = false
    }
    
    /*
    override func rightMouseDown(with event: NSEvent) {
        super.rightMouseDown(with: event)
    }
    */

    override func hitTest(_ point: NSPoint) -> NSView? {
        if (super.hitTest(point) != nil) {
            return self
        }
        else {
            return nil
        }
    }
    
    override func acceptsFirstMouse(for event: NSEvent?) -> Bool {
        return true
    }
    
    override func menu(for event: NSEvent) -> NSMenu? {
        let menu = NSMenu(title: "Popup")
        var tag:Int = 0
        let MIDILearnMenuItem = NSMenuItem(title: "MIDI Learn", action: #selector(MIDILearnItemClicked(sender:)), keyEquivalent: "")
        MIDILearnMenuItem.tag = tag
        MIDILearnMenuItem.target = self
        menu.addItem(MIDILearnMenuItem)
        tag += 1
        let MIDIForgetMenuItem = NSMenuItem(title: "MIDI Forget", action: #selector(MIDILearnItemClicked(sender:)), keyEquivalent: "")
        MIDIForgetMenuItem.tag = tag
        MIDIForgetMenuItem.target = self
        menu.addItem(MIDIForgetMenuItem)
        return menu
    }
    
    @objc func MIDILearnItemClicked(sender: NSMenuItem) {
        NSLog("BlamVST: \(UIName!) MIDILearnItemClicked \(sender.tag)")
        if (sender.tag == 0) {
            MIDILearn = true
            sendAction(action, to: target)
            MIDILearn = false
        }
        else {
            MIDIForget = true
            sendAction(action, to: target)
            MIDIForget = false
        }
    }
    
    override func mouseUp(with event: NSEvent) {
        super.mouseDown(with: event)
        dragging = false
        if (!mouseInside) {
            hideTooltip()
        }
        if (releaseToCenter) {
            knobValue = 0.5
            //NSLog("BlamVST: action")
        }
        endEditing = true
        sendAction(action, to: target)
        endEditing = false
    }
    
    override func mouseDragged(with event: NSEvent) {
        super.mouseDragged(with: event)
        let location = event.locationInWindow
        let diff = location.y - prevLocation.y
        prevLocation = location
        if NSEvent.modifierFlags.contains(NSEvent.ModifierFlags.command) {
            knobValue = defaultValue
        }
        else {
            var knobIncr: Float
            if NSEvent.modifierFlags.contains(NSEvent.ModifierFlags.shift) {
                knobIncr = knobSensitivity*Float(diff)/5
            }
            else {
                knobIncr = knobSensitivity*Float(diff)
            }
            if (zeroSnap && !stepped) {
                if (knobValue! < 0.5 && knobValue! + knobIncr > 0.5) {
                    knobValue = 0.5
                    clockwiseHysteresis = true
                    hysteresis = 0
                }
                else if (knobValue! > 0.5 && knobValue! + knobIncr < 0.5) {
                    knobValue = 0.5
                    counterClockwiseHysteresis = true
                    hysteresis = 0
                }
                if (clockwiseHysteresis) {
                    if (knobIncr < 0) {
                        clockwiseHysteresis = false
                    }
                    else if hysteresis < hysteresisAmount {
                        hysteresis += knobIncr
                    }
                    else if (hysteresis >= hysteresisAmount) {
                        clockwiseHysteresis = false
                    }
                }
                else if (counterClockwiseHysteresis) {
                    if (knobIncr > 0) {
                        counterClockwiseHysteresis = false
                    }
                    else if hysteresis < hysteresisAmount {
                        hysteresis -= knobIncr
                    }
                    else if (hysteresis >= hysteresisAmount) {
                        counterClockwiseHysteresis = false
                    }
                }
                if (!clockwiseHysteresis && !counterClockwiseHysteresis) {
                    knobValue! += knobIncr
                }
            }
            else {
                knobValue! += knobIncr
            }
            if (knobValue! > 1.0) {
                knobValue = 1.0
            }
            else if (knobValue! < 0.0) {
                knobValue = 0.0
            }
        }
        if stepped {
            steppedValue = Int((knobValue!*Float(numSteps-1)).rounded())
            if (steppedValue != steppedValuePrev) {
                //NSLog("BlamVST: action")
                sendAction(action, to: target)
                steppedValuePrev = steppedValue!
            }
        }
        else {
            //NSLog("BlamVST: action")
            sendAction(action, to: target)
        }
        showTooltip()
        dragging = true
    }
}
