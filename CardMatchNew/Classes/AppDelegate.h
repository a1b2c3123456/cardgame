#ifndef __APPDELEGATE_H__
#define __APPDELEGATE_H__

#include "cocos2d.h"

class AppDelegate : public cocos2d::Application
{
public:
    AppDelegate();
    virtual ~AppDelegate();

    virtual void initGLContextAttrs();
    virtual bool applicationDidFinishLaunching();
    virtual void applicationDidEnterBackground();
    virtual void applicationWillEnterForeground();
};

#endif