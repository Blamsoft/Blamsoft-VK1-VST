//
//  Popup.swift
//  macOSAUInstrument
//
//  Created by Andrew John Best on 7/28/17.
//  Copyright © 2017 Blamsoft, Inc. All rights reserved.
//

import Cocoa

@IBDesignable class Popup: NSControl {
    
    @IBInspectable var xOriginOffset:CGFloat = 0
    var myView:NSView!
    var defaultItem:Int = 1
    var selectedItem:Int = 0 {
        didSet {
            mytextField.stringValue = "\(itemNames![selectedItem])"
        }
    }
    var itemNames: [String]? = ["Item 0", "Item 1", "Item 2"]
    var UIName:String? = "UI Name"
    
    var beginEditing: Bool = false
    var endEditing: Bool = false
    var MIDILearn: Bool = false
    var MIDIForget: Bool = false

    @IBOutlet weak var mytextField: NSTextField!
    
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
        selectedItem = defaultItem
    }
    
    func loadViewFromNib() -> NSView {
        let bundle = Bundle(for: type(of: self))
        var topLevelObjects: NSArray? = NSArray()
        bundle.loadNibNamed("Popup", owner: self, topLevelObjects: &topLevelObjects)
        let views = topLevelObjects?.filter { $0 is NSView }
        return views?[0] as! NSView
    }
    
    override func prepareForInterfaceBuilder() {
        doLayout(interfaceBuilder: true)
    }
    
    override func layout() {
        super.layout()
        doLayout(interfaceBuilder: false)
    }
    
    func doLayout(interfaceBuilder: Bool) {
        // resize
        if (interfaceBuilder) {
            mytextField.frame.origin.x = myView.frame.origin.x + xOriginOffset
            mytextField.frame.origin.y = myView.frame.origin.y
            mytextField.frame.size.width = frame.size.width
            mytextField.frame.size.height = frame.size.height-3
        }
        else {
            DispatchQueue.main.async {
                self.mytextField.frame.origin.x = self.myView.frame.origin.x + self.xOriginOffset
                self.mytextField.frame.origin.y = self.myView.frame.origin.y
                self.mytextField.frame.size.width = self.frame.size.width
                self.mytextField.frame.size.height = self.frame.size.height-3
            }
        }
    }
    
    func showTooltip() {
        NSLog("BlamVST: showTooltip")
        let origin = self.convert(self.frame.origin, to: superview)
        let point = NSPoint(x: origin.x/2 + 20, y: origin.y/2 - 22)
        let stringValue = "\(UIName!): \(itemNames![selectedItem])"
        (superview as! MainView).showTooltip(location: point, text: stringValue);
    }
    
    func hideTooltip() {
        (superview as! MainView).hideTooltip();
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
    }
    
    override func mouseExited(with event: NSEvent) {
        super.mouseExited(with: event)
        hideTooltip()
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
    
    override func mouseDown(with event: NSEvent) {
        super.mouseDown(with: event)
        if NSEvent.modifierFlags.contains(NSEvent.ModifierFlags.command) {
            selectedItem = defaultItem
            showTooltip()
            NSLog("BlamVST: popup reset to default")
        }
        else {
            popUpMenu(event: event)
        }
    }
    
    func popUpMenu(event: NSEvent) {
        let menu = NSMenu(title: "Popup")
        var tag:Int = 0
        for itemName in itemNames! {
            let menuItem = NSMenuItem(title: itemName, action: #selector(itemClicked(sender:)), keyEquivalent: "")
            menuItem.tag = tag
            menuItem.target = self
            menu.addItem(menuItem)
            tag += 1
        }
        NSMenu.popUpContextMenu(menu, with: event, for: myView)
        beginEditing = true
        sendAction(action, to: target)
        beginEditing = false
        endEditing = true
        sendAction(action, to: target)
        endEditing = false
    }
    
    @objc func itemClicked(sender: NSMenuItem) {
        NSLog("BlamVST: itemClicked \(sender.tag)")
        selectedItem = sender.tag
    }
}
