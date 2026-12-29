'use strict';
// The one place for the names, the port and the paths. app/home.c has the port too (PORT).
const path = require('path');
const APP = 'com.carina.home';
module.exports = {
  APP,
  OVERLAY: APP + '.overlay',
  PORT: 8674,
  DATA: process.env.CARINA_DATA || '/var/lib/carina',
  APPS: '/media/developer/apps/usr/palm/applications',
  INIT: '/var/lib/webosbrew/init.d/50-carina',
  HERE: __dirname,
  ROOT: path.dirname(__dirname)
};
