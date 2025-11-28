#include "ofApp.h"

//--------------------------------------------------------------
void ofApp::setup() {
	// Use normalized texture coordinates and GL_TEXTURE_2D textures
	ofDisableArbTex();
	vidGrabber.setup(640, 480);
	fbo.allocate(ofGetWidth(), ofGetHeight(), GL_RGBA);
	// intermediate FBO that will hold the camera image as a GL_TEXTURE_2D
	srcFbo.allocate(vidGrabber.getWidth(), vidGrabber.getHeight(), GL_RGBA);
	shader_passthrough.load("shaders/passthrough");
	shader_blinky.load("shaders/blinky");
	shader_crtgeom.load("shaders/crt-geom");
	// Log whether the shader reports as loaded; detailed compile logs
	// are emitted by openFrameworks during `load()` on this OF build.
	ofLogNotice("ofApp") << "shader loaded after load=" << shader_blinky.isLoaded();
	plane.set(vidGrabber.getWidth(), vidGrabber.getHeight(), 2, 2);
	plane.mapTexCoords(0, 1, 1, 0);

	// Setup ImGui
	gui.setup();
}

//--------------------------------------------------------------
void ofApp::update() {
	vidGrabber.update();
	if (vidGrabber.isFrameNew()) {
		// copy the camera texture into srcFbo (this creates a GL_TEXTURE_2D copy)
		srcFbo.begin();
		ofClear(0, 0, 0, 255);
		// draw the grabber into the srcFbo; ofTexture::draw will handle the rectangle->2D rendering
		vidGrabber.draw(0, 0, srcFbo.getWidth(), srcFbo.getHeight());
		srcFbo.end();

		fbo.begin();
		// Clear to black to make shader output visible when debugging
		ofClear(0, 0, 0, 255);

		switch (currentShaderIndex) {
		case 0:
			shader_passthrough.begin();
			break;
		case 1:
			shader_blinky.begin();
			break;
		case 2:
			shader_crtgeom.begin();
			break;
		default:
			shader_passthrough.begin();
			break;
		}

		if (srcFbo.isAllocated()) {
			// Bind the src texture to the shader explicitly and set helpful uniforms.
			// Use texture unit 0 for consistency.
			if (currentShaderIndex == 0) {
				shader_passthrough.setUniformTexture("tex0", srcFbo.getTexture(), 0);
			} else if (currentShaderIndex == 1) {
				shader_blinky.setUniformTexture("Source", srcFbo.getTexture(), 0);
				shader_blinky.setUniform4f("SourceSize",
					(float)srcFbo.getWidth(), (float)srcFbo.getHeight(),
					1.0f / (float)srcFbo.getWidth(), 1.0f / (float)srcFbo.getHeight());
				shader_blinky.setUniform1i("FrameCount", ofGetFrameNum());
			} else if (currentShaderIndex == 2) {
				shader_crtgeom.setUniformTexture("Source", srcFbo.getTexture(), 0);
				shader_crtgeom.setUniform2f("SourceSize", (float)srcFbo.getWidth(), (float)srcFbo.getHeight());
				shader_crtgeom.setUniform1i("FrameCount", ofGetFrameNum());
				shader_crtgeom.setUniform1f("Curvature", crtCurvature);
				shader_crtgeom.setUniform1f("ScanlineIntensity", crtScanline);
				shader_crtgeom.setUniform1f("DotMask", crtDotMask);
			}

			// Ensure blinky intensity uniform is set when blinky is active
			if (currentShaderIndex == 1) {
				shader_blinky.setUniform1f("Intensity", blinkyIntensity);
			}

			srcFbo.getTexture().bind();
			ofPushMatrix();
			ofTranslate(ofGetWidth() / 2, ofGetHeight() / 2);

			plane.draw();

			ofPopMatrix();
			srcFbo.getTexture().unbind();
		}

		switch (currentShaderIndex) {
		case 0:
			shader_passthrough.end();
			break;
		case 1:
			shader_blinky.end();
			break;
		default:
			shader_passthrough.end();
			break;
		}

		fbo.end();

		// Debug: read back the FBO pixels and log the center pixel color so we can tell
		// whether the shader actually wrote into the FBO.
		if (debug) {
			ofPixels pix;
			fbo.readToPixels(pix);
			if (pix.getWidth() > 0 && pix.getHeight() > 0) {
				ofColor c = pix.getColor(pix.getWidth() / 2, pix.getHeight() / 2);
				ofLogNotice("ofApp") << "FBO center pixel RGBA=" << c.r << "," << c.g << "," << c.b << "," << c.a
									 << " fboSize=" << pix.getWidth() << "x" << pix.getHeight();
			} else {
				ofLogWarning("ofApp") << "FBO readToPixels returned empty pixels";
			}
		}
	}
}

//--------------------------------------------------------------
void ofApp::draw() {
	// Always draw the FBO (the shader renders into the FBO during update)
	fbo.draw(0, 0);

	// Small preview of the raw camera texture for comparison
	if (debug) {
		if (vidGrabber.getTexture().isAllocated()) {
			vidGrabber.draw(10, 20, 160, 120);
		}
	}

	// ImGui controls
	gui.begin();
	ImGui::Begin("Shader Controls");
  ImGui::Text("Active shader: %d", currentShaderIndex);
  switch(currentShaderIndex) {
    case 0:
      ImGui::Text("Passthrough");
      break;
    case 1:
      if (ImGui::CollapsingHeader("Blinky")) {
        ImGui::SliderFloat("Intensity", &blinkyIntensity, 0.0f, 10.0f);
      }
      break;
    case 2:
      if (ImGui::CollapsingHeader("CRT Geom")) {
        ImGui::SliderFloat("Curvature", &crtCurvature, 0.0f, 1.5f);
        ImGui::SliderFloat("Scanline", &crtScanline, 0.0f, 1.0f);
        ImGui::SliderFloat("Dot Mask", &crtDotMask, 0.0f, 1.0f);
      }
      break;
    default:
      ImGui::Text("Unknown");
      break;
  }
	ImGui::End();
	gui.end();
}

//--------------------------------------------------------------
void ofApp::exit() {
}

//--------------------------------------------------------------
void ofApp::keyPressed(int key) {
	if (key == ' ') {
		currentShaderIndex = (currentShaderIndex + 1) % numShaders;
		ofLogNotice("ofApp") << "Switched to shader index " << currentShaderIndex;
	}
	if (key == 'd' || key == 'D') {
		debug = !debug;
		ofLogNotice("ofApp") << "Debug mode " << (debug ? "enabled" : "disabled");
	}
	if (key == '[') {
		switch (currentShaderIndex) {
		case 1:
			// Decrease blinky intensity
			blinkyIntensity = std::max(0.1f, blinkyIntensity - 0.1f);
			ofLogNotice("ofApp") << "Decreased Intensity to " << blinkyIntensity;
			break;
		default:
			break;
		}
	}
	if (key == ']') {
		switch (currentShaderIndex) {
		case 1:
			// Increase blinky intensity
			blinkyIntensity = std::min(10.0f, blinkyIntensity + 0.1f);
			ofLogNotice("ofApp") << "Increased Intensity to " << blinkyIntensity;
			break;
		default:
			break;
		}
	}
}

//--------------------------------------------------------------
void ofApp::keyReleased(int key) {
}

//--------------------------------------------------------------
void ofApp::mouseMoved(int x, int y) {
}

//--------------------------------------------------------------
void ofApp::mouseDragged(int x, int y, int button) {
}

//--------------------------------------------------------------
void ofApp::mousePressed(int x, int y, int button) {
}

//--------------------------------------------------------------
void ofApp::mouseReleased(int x, int y, int button) {
}

//--------------------------------------------------------------
void ofApp::mouseScrolled(int x, int y, float scrollX, float scrollY) {
}

//--------------------------------------------------------------
void ofApp::mouseEntered(int x, int y) {
}

//--------------------------------------------------------------
void ofApp::mouseExited(int x, int y) {
}

//--------------------------------------------------------------
void ofApp::windowResized(int w, int h) {
}

//--------------------------------------------------------------
void ofApp::gotMessage(ofMessage msg) {
}

//--------------------------------------------------------------
void ofApp::dragEvent(ofDragInfo dragInfo) {
}
