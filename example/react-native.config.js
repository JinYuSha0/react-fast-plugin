const path = require('node:path');
const { withWorkspaceModule } = require('@craby/devkit');

const modulePackagePath = path.resolve(__dirname, '../packages/react-native-fastupdate');
const config = {};

module.exports = withWorkspaceModule(config, modulePackagePath);
