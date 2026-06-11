/**
 * Descripción: RemoteInterfaceControl.js
 * Fecha Creación:01-07-2019		Creado por: Miguel Queiruga Portela
 * Fecha Revision:					Revisado por:
 * Modificaciones:
 * Fecha Modificación:          Modificado por: 
 *
 * (c)2019 DSIplus & CIN group
 */

//funciones para enviar comandos de control desde cliente al servidor

const valorComandos = {}; //aqui guardamos el valor de los comandos

////////////enviar comandos de control/////////////////////
function getDateTime() //retorna una string para colocar en el atributo datetime del XML de mensaje
{
	const ahora = new Date();
	const fecha = ahora.getFullYear() + '-' + mejorarDigitos((ahora.getMonth()+1).toString()) + '-' + mejorarDigitos((ahora.getDate()).toString());
	const hora = mejorarDigitos(ahora.getHours().toString()) + ':' + mejorarDigitos(ahora.getMinutes().toString()) + ':' + mejorarDigitos(ahora.getSeconds().toString());
	return fecha + ' ' + hora;
}
function mejorarDigitos(numeroString) //pone numeros <10 con dos digitos
{
	if (numeroString.length < 2) {
		numeroString = '0' + numeroString;
	}
	return numeroString;
}


function SendRemoteInterfaceControl(comandosControl) //envia un mensaje XML al servidor con los <Control>
{//comandosControl = [ ['comando1', 123], ['comando2', 456], ['comando3', 789] ]
	if (!connected) {
		alert(traductor.GetText('message-disconnected-explanation'));
	}

	let listaComandos = [];
	const datetime = getDateTime();
	for (let i = 0; i < comandosControl.length; i++) {
		const control = `<Control id="${comandosControl[i][0]}" value="${comandosControl[i][1]}">`;
		listaComandos.push(control);
	}
	const stringComandos = listaComandos.join('');
	const content = `<Data datetime="${datetime}"> ${stringComandos} </Data>`;

	let msg = commandmsg;
	msg = msg.replace('%1', 'control');
	msg = msg.replace('%2', content);

	console.log("Mensaje de control");

	if(connected && websocket != null)
		websocket.send(msg);

	//console.log(msg);//miguel, borrar esto
}

function SendRemoteInterfaceSignalRequest() //envia un mensaje XML al servidor con los <Control>
{
	const content = ``;

	let msg = commandmsg;
	msg = msg.replace('%1', 'signalrequest');
	msg = msg.replace('%2', content);

	console.log("Mensaje de control");

	if(connected && websocket != null)
		websocket.send(msg);
}