#include "ofApp.h"

void ofApp::setup(){
	minDistance = 1.0;
	leftMouseButtonPressed = false;
	ofSetVerticalSync(false);
	ofEnableBlendMode(OF_BLENDMODE_ADD);
}

void ofApp::update(){
	if (leftMouseButtonPressed) {
		ofPoint mousePos(ofGetMouseX(), ofGetMouseY());
		if (lastPoint.distance(mousePos) >= minDistance) {
			// Calculates Euclidean distance between point a and b
			currentPolyline.curveTo(mousePos);
			lastPoint = mousePos;
		}
	}
}

void ofApp::draw(){
	ofBackground(0);
	for (int i=0; i<polylines.size(); i++) {

		// Drawing the polyline
		ofPolyline polyline = polylines[i];
		polyline.draw();

		// Drawing evenly spaced tangents along the polyline
		// Attempt at color noise
			//	int r, g, b;
			//	r = ofNoise(ofGetElapsedTimef())*255;
			//	g = ofNoise(ofGetElapsedTimef()+150)*255;
			//	b = ofNoise(ofGetElapsedTimef()+1500)*255;
			//	ofSetColor(r,g,b);
//		ofSetColor(139, 33, 219, 50); // set color to a mid purple
		ofColor myColor;
		int hue = i*50;
		if (hue >= 255) {
			hue = 10;
		}
		
		myColor.setHsb(hue, 100, 100, 50);
		ofSetColor(myColor);
		float tangentLength = 300; // length of tangent lines
		for (int p=0; p<500; p+=1) {
			ofVec3f point = polyline.getPointAtPercent(p/500.0);
			float floatIndex = polyline.getIndexAtPercent(p/500.0);
			ofVec3f tangent = polyline.getTangentAtIndexInterpolated(floatIndex) * tangentLength;
			ofDrawLine(point-tangent/2, point+tangent/2);
		}
	}

	ofSetColor(255);  // White color while drawing line
	currentPolyline.draw();
}

//--------------------------------------------------------------
void ofApp::keyPressed(int key){

}

//--------------------------------------------------------------
void ofApp::keyReleased(int key){

}

//--------------------------------------------------------------
void ofApp::mouseMoved(int x, int y ){

}

//--------------------------------------------------------------
void ofApp::mouseDragged(int x, int y, int button){

}

//--------------------------------------------------------------
void ofApp::mousePressed(int x, int y, int button){
	if (button == OF_MOUSE_BUTTON_LEFT) {
		leftMouseButtonPressed = true;
		currentPolyline.curveTo(x, y);
		currentPolyline.curveTo(x, y);  // Necessary duplicate for first control point
		lastPoint.set(x, y);  // Set the x and y of a ofVec2f in a single line
	}
	
	if (button == OF_MOUSE_BUTTON_RIGHT) {
		polylines.clear();        // Deletes all the saved lines
		currentPolyline.clear();  // Cancels the current brush stroke just in case
	}
}

//--------------------------------------------------------------
void ofApp::mouseReleased(int x, int y, int button){
	if (button == OF_MOUSE_BUTTON_LEFT) {
		leftMouseButtonPressed = false;
		currentPolyline.curveTo(x, y);   // Necessary duplicate for last control point
		currentPolyline.simplify(0.75);
		polylines.push_back(currentPolyline);
		currentPolyline.clear();  // Erase the vertices, allows us to start a new brush stroke
	}
}

//--------------------------------------------------------------
void ofApp::windowResized(int w, int h){

}

//--------------------------------------------------------------
void ofApp::gotMessage(ofMessage msg){

}

//--------------------------------------------------------------
void ofApp::dragEvent(ofDragInfo dragInfo){

}
