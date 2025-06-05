/*
 * Copyright (c) 2023 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#import "KeelsPluginRegistry.h"
#import "PluginContext.h"

@interface KeelsPluginRegistry () {
    PluginContext *_pluginContext;
}

@property (nonatomic, strong) NSMutableDictionary<NSString*, id<IKeelsPlugin>> *pluginDictionary;
@end

@implementation KeelsPluginRegistry

- (instancetype)initKeelsPluginRegistry:(PluginContext *)pluginContext {
    self = [super init];
    if (self) {
        _pluginContext = pluginContext;
    }
    return self;
}

- (void)registryPlugin:(NSString *)name {
    NSLog(@"KeelsPluginRegistry->%@ registry plugin: %@", self, name);
    Class PluginClass = NSClassFromString(name);
    if (PluginClass == Nil) {
        NSLog(@"KeelsPluginRegistry->%@ pluginClass do not found", self);
        return;
    } 
    id<IKeelsPlugin> plugin = (id<IKeelsPlugin>)[[PluginClass alloc] init];
    if (plugin == nil) {
        NSLog(@"KeelsPluginRegistry->%@ plugin do not exist", self);
    } else if (![plugin conformsToProtocol:@protocol(IKeelsPlugin)]) {
        NSLog(@"KeelsPluginRegistry->%@ plugin not follow IKeelsPlugin Protocal", self);
    } else {
        if ([self hasPlugin:name]) {
            NSLog(@"KeelsPluginRegistry->%@ plugin: %@ already registered", self, name);
        } else {
            NSLog(@"KeelsPluginRegistry->%@ plugin: %@ is successfully registered", self, name);
            @synchronized (self) {
                [self.pluginDictionary setObject:plugin forKey:name];
            }
            [plugin onRegistry:_pluginContext];
        }
    }
}

- (void)registryPlugins:(NSArray *)pluginList {
    for (NSString *pluginName in pluginList) {
        [self registryPlugin:pluginName];
    }
}

- (void)unRegistryPlugin:(NSString *)name {
    id<IKeelsPlugin> plugin = self.pluginDictionary[name];
    if (plugin != nil) {
        NSLog(@"KeelsPluginRegistry->%@ unRegistry Plugin %@", self, name);
        [plugin onUnRegistry:_pluginContext];
        @synchronized (self) {
            [self.pluginDictionary removeObjectForKey:name];
        }
    }
}

- (void)unRegistryPlugins:(NSArray *)pluginList {
    for (NSString *pluginName in pluginList) {
        [self unRegistryPlugin:pluginName];
    }
}

- (void)unRegistryAllPlugins {
    for (NSString *pluginName in self.pluginDictionary.allKeys) {
        [self unRegistryPlugin:pluginName];
    }
    @synchronized (self) {
        [self.pluginDictionary removeAllObjects];
    }
}

- (Boolean)hasPlugin:(NSString *)name {
    return [self.pluginDictionary.allKeys containsObject:name];
}

- (id<IKeelsPlugin>)getPlugin:(NSString *)name {
    if ([self hasPlugin:name]) {
        return self.pluginDictionary[name];
    }
    NSLog(@"KeelsPluginRegistry->%@ get plugin: %@ failed!", self, name);
    return nil;
}

#pragma mark --private

- (NSMutableDictionary *)pluginDictionary {
    if (!_pluginDictionary) {
        _pluginDictionary = [[NSMutableDictionary alloc] init];
    }
    return _pluginDictionary;
}

- (void)dealloc {
    NSLog(@"KeelsPluginRegistry->%@ dealloc", self);
}
@end