const net = require('net');
const modbus = require('jsmodbus');

const server = new net.Server();
const holding = Buffer.alloc(100); 

const modbusServer = new modbus.server.TCP(server, {
    holding: holding
});

modbusServer.on('connection', (client) => {
    console.log('Modbus Client Connected');
});


setInterval(() => {
    const temp = (50 + Math.random() * 10).toFixed(2);    // 50 - 60
    const vibrate = (0.2 + Math.random() * 0.1).toFixed(3); // 0.2 - 0.3

    
    holding.writeUInt16BE(parseInt(temp), 0);  
    holding.writeUInt16BE(parseInt((vibrate * 1000).toFixed(0)), 2); 

    console.log(`Updated Registers: Temp=${temp}, Vibration=${vibrate}`);
}, 2000);


server.listen(1502, () => {
    console.log('Modbus TCP Server running on port 1502');
});
