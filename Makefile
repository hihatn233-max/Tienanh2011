ARCHS = arm64 arm64e
TARGET = iphone:clang:latest:14.0
INSTALL_TARGET_PROCESSES = FreeFire

include $(THEOS)/makefiles/common.mk

TWEAK_NAME = FFESP
FFESP_FILES = Tweak.xm ff_game.cpp FFOverlay.mm
FFESP_CFLAGS = -fobjc-arc -O2 -Wno-deprecated-declarations -Wno-unused-parameter
FFESP_CCFLAGS = -std=c++17
FFESP_FRAMEWORKS = UIKit QuartzCore Foundation
FFESP_LIBRARIES = substrate

include $(THEOS_MAKE_PATH)/tweak.mk
