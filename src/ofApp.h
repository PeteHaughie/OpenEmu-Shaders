#pragma once

#include "ofMain.h"
#include "ofxImGui.h"

class ofApp : public ofBaseApp{

	public:
		void setup() override;
		void update() override;
		void draw() override;
		void exit() override;

		void keyPressed(int key) override;
		void keyReleased(int key) override;
		void mouseMoved(int x, int y ) override;
		void mouseDragged(int x, int y, int button) override;
		void mousePressed(int x, int y, int button) override;
		void mouseReleased(int x, int y, int button) override;
		void mouseScrolled(int x, int y, float scrollX, float scrollY) override;
		void mouseEntered(int x, int y) override;
		void mouseExited(int x, int y) override;
		void windowResized(int w, int h) override;
		void dragEvent(ofDragInfo dragInfo) override;
		void gotMessage(ofMessage msg) override;

		ofVideoGrabber vidGrabber;
		ofFbo fbo;
		ofFbo srcFbo;
		int currentShaderIndex;
		ofShader shader_passthrough, shader_blinky, shader_crtgeom;
		int numShaders = 3;
		ofPlanePrimitive plane;
		bool debug = false;

		// variables for shaders
		float blinkyIntensity = 2.0f;

	    // CRT Geom parameters (simple subset for minimal port)
	    float crtCurvature = 0.7f;
	    float crtScanline = 0.35f;
	    float crtDotMask = 0.25f;

		// ImGui wrapper
		ofxImGui::Gui gui;
};
