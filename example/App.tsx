/**
 * Sample React Native App
 * https://github.com/facebook/react-native
 *
 * @format
 */

import { useCallback, useState } from 'react';
import { Button, StyleSheet, Text,  View } from 'react-native';
import {
  SafeAreaProvider,
  SafeAreaView,
} from 'react-native-safe-area-context';
import { ReactNativeFastupdate } from 'react-native-fastupdate';

function App() {
  const [updateInfo, setUpdateInfo] = useState<string>()
  const [lastUpdateInfo, setLastUpdateInfo] = useState<any>()
  const [downloadInfo, setDownloadInfo] = useState<string>()
  const [versionInfo, setVersionInfo] = useState<string>()

  const setup = useCallback(() => {
    ReactNativeFastupdate.setup({ domain: 'http://172.27.64.196:8787' });
  }, [])

  const checkUpdate = useCallback(async () => {
    const res = await ReactNativeFastupdate.checkUpdate()
    setLastUpdateInfo(res)
    setUpdateInfo(JSON.stringify(res, null, 2))
  }, [])

  const downloadUpdate = useCallback(async () => {
    if (!lastUpdateInfo) {
      setDownloadInfo('checkUpdate first')
      return
    }

    const subscriptions = [
      ReactNativeFastupdate.onDownloadStart(() => {
        setDownloadInfo('download started')
      }),
      ReactNativeFastupdate.onDownloadProgress(event => {
        setDownloadInfo(`progress: ${Math.round(event.progress * 100)}%`)
      }),
      ReactNativeFastupdate.onDownloadSucceed(() => {
        setDownloadInfo('download succeeded')
      }),
      ReactNativeFastupdate.onDownloadFailed(error => {
        setDownloadInfo(`download failed: ${error.reason}`)
      }),
    ]

    try {
      const path = await ReactNativeFastupdate.downloadUpdate(lastUpdateInfo)
      setDownloadInfo(`saved to: ${path}`)
      const versions = await ReactNativeFastupdate.getAllVersions()
      setVersionInfo(`version: ${JSON.stringify(versions, null, 2)}`)
    } finally {
      subscriptions.forEach(unsubscribe => unsubscribe())
    }
  }, [lastUpdateInfo])

  return (
    <SafeAreaProvider>
      <SafeAreaView>
        <Button onPress={setup} title='setup'/>
        <View style={{ height: 30 }}/>
        <Button onPress={checkUpdate} title='checkUpdate'/>
        <View style={{ height: 30 }}/>
        <Button onPress={downloadUpdate} title='downloadUpdate'/>
        <View style={{ height: 30 }}/>
        <Text style={{ color: '#FFF' }}>{updateInfo}</Text>
        <Text style={{ color: '#FFF' }}>{downloadInfo}</Text>
        <Text style={{ color: '#FFF' }}>{versionInfo}</Text>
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
