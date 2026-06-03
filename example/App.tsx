/**
 * Sample React Native App
 * https://github.com/facebook/react-native
 *
 * @format
 */

import { useCallback, useState } from 'react';
import { Button, StatusBar, StyleSheet, Text, useColorScheme, View } from 'react-native';
import {
  SafeAreaProvider,
  SafeAreaView,
} from 'react-native-safe-area-context';
import { ReactNativeFastupdate } from 'react-native-fastupdate';

function App() {
  const isDarkMode = useColorScheme() === 'dark';

  const [updateInfo, setUpdateInfo] = useState<string>()

  const setup = useCallback(() => {
    ReactNativeFastupdate.setup({ domain: 'https://example.com' });
  }, [])

  const checkUpdate = useCallback(async () => {
    const res = await ReactNativeFastupdate.checkUpdate()
    setUpdateInfo(JSON.stringify(res, null, 2))
  }, [])

  return (
    <SafeAreaProvider>
      <StatusBar barStyle={isDarkMode ? 'light-content' : 'dark-content'} />

      <SafeAreaView>
        <Button onPress={setup} title='setup'/>
        <View style={{ height: 30 }}/>
        <Button onPress={checkUpdate} title='checkUpdate'/>
        <View style={{ height: 30 }}/>
        <Text style={{ color: '#FFF' }}>{updateInfo}</Text>
      </SafeAreaView>
    </SafeAreaProvider>
  );
}


const styles = StyleSheet.create({
  container: {
    flex: 1,
  },
});

export default App;
