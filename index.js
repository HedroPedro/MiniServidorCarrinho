const process = require('process')
const WebSocket = require('ws')

let socketToSend = null;
const server = new WebSocket.WebSocketServer({ port: 8080 }, () => {
    console.debug('Servidor aberto na porta ' + 8080);
});

const commandTable = {
    'w': {cmd: 'forward'},
    's': {cmd: 'backward'},
    'a': {cmd: 'left'},
    'd': {cmd: 'right'},
}

server.on('connection', (ws) => {

    if (socketToSend) {
        ws.close(1000, 'Apenas uma conexão permitida');
        return;
    }
    socketToSend = ws;
    
    console.debug('Carrinho conectado!');
    ws.on('message', (msg) => {
        const json = JSON.parse(msg);
        console.table(json);
    });

    ws.on('close', () => {
        socketToSend = null;
    });
});

process.stdin.setRawMode(true);
process.stdin.resume();
process.stdin.on('data', (key) => {
    if (key.toString() === '\u0003') {
        process.exit();
    }
    
    const keyPressed = key.toString().toLowerCase()
    if (socketToSend && socketToSend.readyState === WebSocket.OPEN) {
        const toSend = commandTable[keyPressed] || {cmd: 'stop'}
        socketToSend.send(JSON.stringify(toSend));
    }
});
