//
//  MainView.swift
//  macOSAUInstrument
//
//  Created by Andrew John Best on 7/20/17.
//  Copyright © 2017 Blamsoft, Inc. All rights reserved.
//

import Cocoa

extension String {
    func width(withConstraintedHeight height: CGFloat, font: NSFont) -> CGFloat {
        let constraintRect = CGSize(width: .greatestFiniteMagnitude, height: height)
        let boundingBox = self.boundingRect(with: constraintRect, options: NSString.DrawingOptions.usesLineFragmentOrigin, attributes: [NSAttributedString.Key.font: font], context: nil)
        
        return boundingBox.width
    }
    
    func height(withConstrainedWidth width: CGFloat, font: NSFont) -> CGFloat {
        let constraintRect = CGSize(width: width, height: .greatestFiniteMagnitude)
        let boundingBox = self.boundingRect(with: constraintRect, options: NSString.DrawingOptions.usesLineFragmentOrigin, attributes: [NSAttributedString.Key.font: font], context: nil)
        
        return boundingBox.height
    }
}

class MainView: NSView {

    @IBOutlet weak var myTooltip: NSTextField!
    
    //let tooltipQueue = DispatchQueue(label: "com.blamsoft.tooltip", qos: DispatchQoS.userInteractive)
    
    override init(frame: CGRect) {
        super.init(frame: frame)
    }
    
    required init?(coder aDecoder: NSCoder) {
        super.init(coder: aDecoder)
    }
       
    func showTooltip(location: NSPoint, text:String) {
        //tooltipQueue.async {
        //DispatchQueue.main.async {
            let font = NSFont(name: "Helvetica Neue", size: 11.0)
            let width = text.width(withConstraintedHeight: self.frame.height, font: font!)
            let height = text.height(withConstrainedWidth: self.frame.width, font: font!)
            self.myTooltip.setFrameSize(NSSize(width: width+10, height: height+2))
            if (location.x + width + 10 > self.frame.width) {
                let correctedLocation = NSPoint(x: self.frame.width - width - 20, y: location.y)
                self.myTooltip.setFrameOrigin(correctedLocation)
            }
            else {
                self.myTooltip.setFrameOrigin(location)
            }
            if (location.y < 0) {
                let correctedLocation = NSPoint(x: location.x, y: 42)
                self.myTooltip.setFrameOrigin(correctedLocation)
            }
            self.myTooltip.font = font;
            self.myTooltip.stringValue = " \(text)";
            self.myTooltip.isHidden = false;
        //}
    }
    
    func hideTooltip() {
        myTooltip.isHidden = true;
    }
}
