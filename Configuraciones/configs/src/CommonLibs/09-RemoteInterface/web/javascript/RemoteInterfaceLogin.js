const connectmsg = "<User>%1</User><Password>%2</Password>";

/**
 * Genera la pantalla de login
 * @param {Element} divDestino 
 */
function CreateRemoteInterfaceLogin(divDestino)
{
	const html = 
		`
		<div class="w3-modal" style="display:block;background-color:#f1f1f1;">
			<div class="w3-modal-content w3-card w3-animate-zoom" style="max-width:600px;">
					<div class="w3-container">
						<div class="w3-section">
							<img src="images/CIN logo.jpeg" ondragstart="return false;" class="noSelection" alt="CIN Advanced Systems Group" width="50%" style="margin-left:auto;margin-right:auto;display:block">
						</div>
					</div>
				  <div class="w3-container">
				    <div class="w3-section">
				      <label><b>${traductor.GetText('message-username')}</b></label>
				      <input autocomplete="off" id="username" class="w3-input w3-border w3-margin-bottom" type="text" placeholder="${traductor.GetText('message-username-placeholder')}" name="username" required>
				      <label><b>${traductor.GetText('message-password')}</b></label>
					  <input id="password" class="w3-input w3-border" type="password" placeholder="${traductor.GetText('message-password-placeholder')}" name="password">
					  <div id="isDisconnected" style="display:none" class="w3-section">${traductor.GetText('message-disconnected')}</div>
					  <button id="loginSubmit" class="w3-button w3-block w3-dark-grey w3-section w3-padding" type="submit">${traductor.GetText('message-connect')}</button>
					  <button id="loginOperario" class="w3-button w3-block w3-dark-grey w3-section w3-padding">Conectar como Operario</button>  <!-- loginOperario hardCodeado -->
				    </div>

						<div class="w3-section">
							<p id="loginStatus" ></p>
						</div>
				  </div>
			</div>
		</div>
		`;

	divDestino.innerHTML = html;
	const loginSubmit = document.getElementById("loginSubmit");
	loginSubmit.onclick = SendRemoteInterfaceLogin;
	const loginOperario = document.getElementById("loginOperario");
	loginOperario.onclick = SendRemoteInterfaceLoginOperario;
	
	document.getElementById("username").focus();
	//si se presiona enter, se introducen los datos
	document.getElementById("username")
    .addEventListener("keyup", function(event) {
		event.preventDefault();
		if (event.keyCode === 13) {
			SendRemoteInterfaceLogin();
		}
	});
	document.getElementById("password")
    .addEventListener("keyup", function(event) {
		event.preventDefault();
		if (event.keyCode === 13) {
			SendRemoteInterfaceLogin();
		}
	});
} 

/**
 * Envía usuario y contraseña a servidor
 */
function SendRemoteInterfaceLogin()
{
	const username = document.getElementById("username").value;
	const password = document.getElementById("password").value;
	SendLogin(username, password);
}

/**
 * Envía login como operario directamente
 */
function SendRemoteInterfaceLoginOperario()
{
	const username = "operario";
	const password = "";
	SendLogin(username, password);
}

/**
 * Envía el login con los credenciales indicados
 * @param {string} username 
 * @param {string} password 
 */
function SendLogin (username, password)
{
	let content = connectmsg;
	content = content.replace("%1", username);
	content = content.replace("%2", password);
	let msg = commandmsg;
	msg = msg.replace('%1', 'connect');
	msg = msg.replace('%2', content);
	if(connected && websocket != null)
		websocket.send(msg);
}

/**
 * Procesa información acerca del login. El registro puede ser inválido y se notifica adecuadamente.
 * @param {string} xmlInfo 
 */
function loginInfo(xmlInfo)
{
	const status = xmlInfo.getElementsByTagName("Status")[0];
	const valueAttribute = status.getAttribute("value");
	if (valueAttribute == "AccessDenied") {
		const messageStatus = status.childNodes[0].nodeValue;
		if (messageStatus == "User not registered") {
			const inputUser = document.getElementById("username");
			inputUser.focus();
			inputUser.setSelectionRange(0, inputUser.value.length);
			document.getElementById("loginStatus").innerHTML = traductor.GetText('message-user-not-registered');
			return;
		}
		if (messageStatus == "Invalid Password") {
			const passwordUser = document.getElementById("password");
			passwordUser.focus();
			passwordUser.setSelectionRange(0, passwordUser.value.length);
			document.getElementById("loginStatus").innerHTML = traductor.GetText('message-invalid-password');
			return;
		}
		if (messageStatus == "MaxSessions Reached") {
			document.getElementById("loginStatus").innerHTML = traductor.GetText('message-max-sessions-reached');
			return;
		}
	}
	if (valueAttribute == 'UserConfigurationFailed') {
		const messageStatus = status.childNodes[0].nodeValue;
		document.getElementById("loginStatus").innerHTML = traductor.GetText('message-user-configuration-failed');
		return;
	}
}