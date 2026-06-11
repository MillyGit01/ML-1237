class Schema {
	constructor(name, displayName, draw, position, width, maxHeight) {
		this.name = name;
		this.displayName = displayName;
		this.draw = draw;//ruta de la imagen del schema
		const pos = eval(position);
		this.posX = pos[0];
		this.posY = pos[1];
		this.tamX = eval(width);
		this.maxHeight = maxHeight;
		this.tamY =  maxHeight;

		this.objetosData = [];
		this.objetosTextData = [];
		this.objetosText = [];
		this.objetosProgressBar = [];
		this.objetosButton = [];
		this.objetosButtonImg = [];
		this.objetosComboBox = [];
		this.objetosInput = [];
		this.objetosSpinBox = [];
		this.objetosSlider = [];
		this.objetosCheckBox = [];
		this.objetosRadioButtons = [];
		this.objetosJoystick = [];
		this.objetosImage = [];
		this.objetosImageSuperpuestos = [];  // Aquí se almacenan las imágenes dinámicas que vienen desde DrawImage
		this.elementoSchema = document.getElementById(this.name);

		this.currentClickCommand = "";
		this.clickAllowed = false;
		const elementoPadre = this.elementoSchema.parentElement;
		elementoPadre.addEventListener("click", (event) => {
			if (this.clickAllowed) {
				const offset = elementoPadre.getClientRects()[0];
				const x = event.clientX - offset.left;
				const y = event.clientY - offset.top;
				const width = offset.width;
				const height = offset.height;

				const xRel = x / width;
				const yRel = y / height;
			
				elementoPadre.style.boxShadow = "";
				elementoPadre.style.cursor = "auto";
			
				document.body.style.pointerEvents = "auto";
				document.body.style.cursor = "auto";
				this.clickAllowed = false;

				const comandosConValores = [[this.currentClickCommand, `${xRel},${yRel}`]];
				SendRemoteInterfaceControl(comandosConValores);
			}
		});
	}
	
	asociarData(objetoData) {
		this.objetosData.push(objetoData);
		this.elementoSchema.appendChild(objetoData.elementoData);
	}

	asociarTextData(objetoTextData) {
		this.objetosTextData.push(objetoTextData);
		this.elementoSchema.appendChild(objetoTextData.elementoTextData);
		objetoTextData.crearTextData();
	}

	asociarText(objetoText) {
		this.objetosText.push(objetoText);
		this.elementoSchema.appendChild(objetoText.elementoText);
	}

	asociarProgressBar(objetoProgressBar) {
		this.objetosProgressBar.push(objetoProgressBar);
		this.elementoSchema.appendChild(objetoProgressBar.elementoProgressBar);
	}

	asociarButton(objetoButton) {
		this.objetosButton.push(objetoButton);
		objetoButton.crearBoton();
		this.elementoSchema.appendChild(objetoButton.elementoBoton);
	}

	asociarButtonImg(objetoButtonImg) {
		this.objetosButtonImg.push(objetoButtonImg);
		objetoButtonImg.crearBoton();
		this.elementoSchema.appendChild(objetoButtonImg.elementoBoton);
		this.elementoSchema.appendChild(objetoButtonImg.elementoBotonPressed);
		this.elementoSchema.appendChild(objetoButtonImg.elementoBotonDisabled);
	}

	asociarComboBox(objetoComboBox) {
		this.objetosComboBox.push(objetoComboBox);
		objetoComboBox.crearComboBox();
		this.elementoSchema.appendChild(objetoComboBox.elementoComboBox);

	}

	asociarInput(objetoInput) {
		this.objetosInput.push(objetoInput);
		objetoInput.crearInput();
		this.elementoSchema.appendChild(objetoInput.elementoInput);

	}

	asociarSpinBox(objetoSpinBox) {
		this.objetosSpinBox.push(objetoSpinBox);
		objetoSpinBox.crearSpinBox();
		this.elementoSchema.appendChild(objetoSpinBox.elementoSpinBox);

	}

	asociarSlider(objetoSlider) {
		this.objetosSlider.push(objetoSlider);
		objetoSlider.crearSlider();
		//modificamos su orientación, teniendo en cuenta la relacion de aspecto del schema
		if (objetoSlider.orientation == "vertical") {
			objetoSlider.elementoSlider.style.transform = "rotate(-90deg)"; 
			objetoSlider.elementoSlider.style.transformOrigin = "top left";
			objetoSlider.elementoSlider.style.height = `${objetoSlider.tamX}%`;
			objetoSlider.elementoSlider.style.left = `${objetoSlider.posX}%`;
			objetoSlider.elementoSlider.style.top = `${objetoSlider.posY + objetoSlider.tamY}%`;
		}
		this.elementoSchema.appendChild(objetoSlider.elementoSlider);
	}

	asociarCheckBox(objetoCheckBox) {
		this.objetosCheckBox.push(objetoCheckBox);
		objetoCheckBox.schemaName = this.name;
		objetoCheckBox.crearCheckBox();
		this.elementoSchema.appendChild(objetoCheckBox.elementoCheckBox);
	}

	asociarRadioButtons(objetoRadioButtons) {
		this.objetosRadioButtons.push(objetoRadioButtons);
		objetoRadioButtons.schemaName = this.name;
		objetoRadioButtons.crearRadioButtons();
		this.elementoSchema.appendChild(objetoRadioButtons.elementoRadioButtons);
	}

	asociarJoystick(objetoJoystick) {
		this.objetosJoystick.push(objetoJoystick);
		objetoJoystick.crearJoystick();
		//objetoJoystick.elementoJoystick.style.height = objetoJoystick.tamX * this.relacionAspecto + "%";
		this.elementoSchema.appendChild(objetoJoystick.elementoJoystick);
	}

	asociarImage(objetoImage) {
		this.objetosImage.push(objetoImage);
		this.elementoSchema.appendChild(objetoImage.elementoImage);
	}

	enlazarConDiv() {
		this.elementoSchema.classList.add("schema");
		this.elementoSchema.style.position = "relative";

		if (this.draw != undefined) {
			//insertamos la imagen de fondo como etiqueta img, deducimos de ella la relacion de aspecto
			this.imagenFondo = document.createElement("IMG");
			this.imagenFondo.src = this.draw;
			this.imagenFondo.classList.add("noSelection");
			this.imagenFondo.ondragstart = function() { return false; };
			this.firstTimeLoading = true;

			this.elementoSchema.style.backgroundImage = `url("${this.draw}")`;
			this.elementoSchema.style.backgroundSize = "100% 100%";
			const objetoSchema = this;
			this.imagenFondo.onload = function () {
				if (objetoSchema.firstTimeLoading) {  // Así funciona con imágenes que tienen las mismas dimensiones
					document.body.appendChild(objetoSchema.imagenFondo);
					objetoSchema.relacionAspecto = this.width / this.height;
					document.body.removeChild(this);
					this.style.width = "100%";
					this.style.height = "100%";
					objetoSchema.elementoSchema.append(this);
					objetoSchema.firstTimeLoading = false;
				}
				 
				window.dispatchEvent(new Event('resize')); //reajustamos
			}

		} else {
			this.elementoSchema.style.backgroundColor = "white";
			this.relacionAspecto = this.tamX / this.tamY;
		}

		//insertamos el nombre del schema en la esquina superior izquierda;
		this.elementoTitulo = document.createElement("H4");
		this.elementoTitulo.classList.add("noSelection");
		if (this.displayName == true) {
			this.elementoTitulo.innerHTML = this.name;
		}
		this.elementoTitulo.style.position = "absolute";
		this.elementoTitulo.style.top = "8px";
		this.elementoTitulo.style.left = "12px";
		this.elementoTitulo.style.margin = 0;
		this.elementoTitulo.style.padding = 0;
		this.elementoTitulo.style.color = "#777" //gris
		this.elementoSchema.append(this.elementoTitulo);
	}

	reajustarSchema(htmlDefined = undefined) {
		if (htmlDefined == true) {
			const anchoSchema = this.elementoSchema.clientWidth;
			this.elementoSchema.style.height =  anchoSchema / this.relacionAspecto + "px";
		} else {
			//si tenemos definida una imagen para el schema
			if (this.draw != undefined && this.relacionAspecto != undefined) {
				this.elementoSchema.parentNode.style.width = this.tamX + "%";
				let nuevoAlto = this.elementoSchema.parentNode.clientWidth / this.relacionAspecto;
				//revisar si nuevoAlto se nos pasa
				const riElement = document.getElementById("RemoteInterface");
				const altoPorcentaje = nuevoAlto / riElement.clientHeight;
				
				if (altoPorcentaje * 100 > this.maxHeight) {
					nuevoAlto = this.maxHeight / 100 * riElement.clientHeight;
					this.elementoSchema.parentNode.style.width = nuevoAlto * this.relacionAspecto + "px";
				}
				this.elementoSchema.parentNode.style.height = nuevoAlto + "px";
			}
		}

		//reajustamos los datas
		for (let j = 0; j < this.objetosData.length; j++) {
			this.objetosData[j].reajustarData();
		}
		//reajustamos los textDatas
		for (let j = 0; j < this.objetosTextData.length; j++) {
			this.objetosTextData[j].reajustarTextData();
		}
		//reajustamos joysticks
		for (let j = 0; j < this.objetosJoystick.length; j++) {
			const joystick = this.objetosJoystick[j];
			joystick.elementoJoystick.style.height = joystick.tamX * this.relacionAspecto + "%";
		}
		//reajustamos sliders
		for (let j = 0; j < this.objetosSlider.length; j++) {
			const slider = this.objetosSlider[j];
			if (slider.orientation == "vertical") {
				slider.elementoSlider.style.width = `${slider.tamY / this.relacionAspecto}%`;
			}
		}
	}

	updateName(newName) {
		this.name = newName;
		if (this.displayName == true) {
			this.elementoTitulo.innerHTML = this.name;
		}
	}

	clearContainer() {
		this.elementoSchema.innerHTML = "";
		this.enlazarConDiv();
	}

	clearImages() {
		for (let i = 0; i < this.objetosImage.length; i++) {
			this.objetosImage[i].setDisplay(false);
		}
		for (let i = 0; i < this.objetosImageSuperpuestos.length; i++) {
			const elementoImage = this.objetosImageSuperpuestos[i].elementoImage;
			elementoImage.parentNode.removeChild(elementoImage);
		}
		this.objetosImageSuperpuestos = [];
	}

	displayImage(image) {
		for (let i = 0; i < this.objetosImage.length; i++) {
			if (this.objetosImage[i].id == image) {
				this.objetosImage[i].setDisplay(true);
				return;
			}
		}
	}

	activateBorderBlink() {
		this.elementoSchema.classList.add("borderBlink");
	}

	deactivateBorderBlink() {
		this.elementoSchema.classList.remove("borderBlink");
	}

	setBorderColor(color) {
		this.elementoSchema.style.border = `10px solid ${color}`;
	}

	unsetBorder() {
		this.elementoSchema.style.border = "";
	}
	
	drawImage(src) {
		const objetoImage = new Image(undefined, src);
		this.objetosImageSuperpuestos.push(objetoImage);
		this.elementoSchema.appendChild(objetoImage.elementoImage);
		objetoImage.setDisplay(true);
	}

	launchGetClickListener(command) {
		const elementoPadre = this.elementoSchema.parentElement;
		this.currentClickCommand = command;
		elementoPadre.style.boxShadow = "0 0 0 100vmax rgba(0, 0, 0, 0.3)";
		document.body.style.pointerEvents = "none";
		document.body.style.cursor = "not-allowed";
		elementoPadre.style.pointerEvents = "auto";
		elementoPadre.style.zIndex = "100";
		elementoPadre.style.cursor = "crosshair";

		this.clickAllowed = true;
	}

	selectDefect(defectId) {
		const defectElements = this.elementoSchema.querySelectorAll("[defect_id]");
		for (let i = 0; i < defectElements.length; ++i) {
			if (defectElements[i].getAttribute("defect_id") == defectId) {
				defectElements[i].style.outline = "5px solid turquoise";
			} else {
				defectElements[i].style.outline = "";
			}
		}
	}
}

function enlazarSchemas(xmlDoc)
{
	const schemasXML = xmlDoc.getElementsByTagName("Schema");
	for (let i = 0; i < schemasXML.length; i++) {
		const idSchema = schemasXML[i].getAttribute("id");
		const nameSchema = schemasXML[i].getAttribute("name");
		let displayNameSchema = schemasXML[i].getAttribute("displayName");
		if (displayNameSchema == null) {
			displayNameSchema = true;
		} else {
			displayNameSchema = displayNameSchema.toLowerCase() == 'true';
		}
		const drawSchema = schemasXML[i].getAttribute("draw"); //ruta del archivo de imagen
		const positionSchema = schemasXML[i].getAttribute("position");
		const widthSchema = schemasXML[i].getAttribute("width");
		const maxHeightSchema = schemasXML[i].getAttribute("maxHeight");

		const objetoSchema = new Schema(nameSchema, displayNameSchema, drawSchema, positionSchema, widthSchema, maxHeightSchema);
		objetoSchema.id = idSchema;
		
		//le asociamos cada <Data>
		const datas = schemasXML[i].getElementsByTagName("Data");
		for (let j = 0; j < datas.length; j++) {
			const nameData = datas[j].getAttribute("name");
			const idData = datas[j].getAttribute("id");
			const positionData = datas[j].getAttribute("position");
			const sizeData = datas[j].getAttribute("size");
			const angleData = datas[j].getAttribute("angle");
			const colorInRangeData = ParseColor(datas[j].getAttribute("colorInrange"));
			const colorOutRangeData = ParseColor(datas[j].getAttribute("colorOutrange"));

			let señalAsociada = null;
			//cazamos la señal
			for (let k = 0; k < objetosSeñal.length; k++) {
				if (idData == objetosSeñal[k].id) {
					señalAsociada = objetosSeñal[k];
					break;
				}
			}

			const toleranciaMinData = señalAsociada.range[0];
			const toleranciaMaxData = señalAsociada.range[1];
			const nominalValueData = señalAsociada.nominal;
			const symbolData = señalAsociada.symbol;

			const objetoData = new Data(nameData, idData, positionData, sizeData, angleData, colorInRangeData, colorOutRangeData, toleranciaMinData, toleranciaMaxData, nominalValueData, symbolData);
			objetoData.units = señalAsociada.units;
			objetoSchema.asociarData(objetoData);
		}

		//le asociamos cada <TextData>
		const textDatas = schemasXML[i].getElementsByTagName("TextData");
		for (let j = 0; j < textDatas.length; j++) {
			const nameTextData = textDatas[j].getAttribute("name");
			const idTextData = textDatas[j].getAttribute("id");
			const positionTextData = textDatas[j].getAttribute("position");
			const sizeTextData = textDatas[j].getAttribute("size");
			const angleTextData = textDatas[j].getAttribute("angle");

			const objetoTextData= new TextData(nameTextData, idTextData, positionTextData, sizeTextData, angleTextData);
			objetoSchema.asociarTextData(objetoTextData);
		}

		//le asociamos cada <Text>
		const texts = schemasXML[i].getElementsByTagName("Text");
		for (let j = 0; j < texts.length; j++) {
			const positionText = texts[j].getAttribute("position");
			const angleText = texts[j].getAttribute("angle");
			const valueText = texts[j].getAttribute("value");

			const objetoText = new Text(positionText, angleText, valueText);
			objetoSchema.asociarText(objetoText);
		}

		//le asociamos cada <ProgressBar>
		const progressBars = schemasXML[i].getElementsByTagName("ProgressBar");
		for (let j = 0; j < progressBars.length; j++) {
			const nameProgressBar = progressBars[j].getAttribute("name");
			const idProgressBar = progressBars[j].getAttribute("id");
			const positionProgressBar = progressBars[j].getAttribute("position");
			const sizeProgressBar = progressBars[j].getAttribute("size");
			const angleProgressBar = progressBars[j].getAttribute("angle");
			const maxProgressBar = progressBars[j].getAttribute("max");

			const objetoProgressBar = new ProgressBar(nameProgressBar, idProgressBar, positionProgressBar, sizeProgressBar, angleProgressBar, maxProgressBar);
			objetoSchema.asociarProgressBar(objetoProgressBar);
		}

		/* widgets permitidos por servidor */

		//le asociamos cada <Button>
		const buttons = schemasXML[i].getElementsByTagName("Button");
		for (let j = 0; j < buttons.length; j++) {
			const nombreButton = buttons[j].getAttribute("name");
			const idButton = buttons[j].getAttribute("id");
			const posicionButton = buttons[j].getAttribute("position");
			const tamañoButton = buttons[j].getAttribute("size");

			const buttonConfig = getWidgetConfig("Button", idButton);
			if (buttonConfig == false) {continue;} //pasamos de este widget, pues no se encontro su id en los widgets permitidos

			const enabled = buttonConfig.enabled.toLowerCase() == 'true';
			const onclicksend = buttonConfig.onclicksend;
			const onreleasesend = buttonConfig.onreleasesend;
			const critic = buttonConfig.critic.toLowerCase() == 'true';

			const objetoButton = new Button(nombreButton, idButton, enabled, posicionButton, tamañoButton, onclicksend, onreleasesend, critic);
			objetoSchema.asociarButton(objetoButton);
		}

		//le asociamos cada <ButtonImg>
		const buttonsImg = schemasXML[i].getElementsByTagName("ButtonImg");
		for (let j = 0; j < buttonsImg.length; j++) {
			const nombreButton = buttonsImg[j].getAttribute("name");
			const idButton = buttonsImg[j].getAttribute("id");
			const posicionButton = buttonsImg[j].getAttribute("position");
			const tamañoButton = buttonsImg[j].getAttribute("size");

			const buttonImgConfig = getWidgetConfig("ButtonImg", idButton);
			if (buttonImgConfig == false) {continue;} //pasamos de este widget, pues no se encontro su id en los widgets permitidos

			const enabled = buttonImgConfig.enabled.toLowerCase() == 'true';
			const onclicksend = buttonImgConfig.onclicksend;
			const onreleasesend = buttonImgConfig.onreleasesend;
			const img_released = buttonImgConfig.img_released;
			const img_pressed = buttonImgConfig.img_pressed;
			const img_disabled = buttonImgConfig.img_disabled;
			const objetoButtonImg = new ButtonImg(nombreButton, idButton, enabled, posicionButton, tamañoButton, onclicksend, onreleasesend, img_released, img_pressed, img_disabled);
			objetoSchema.asociarButtonImg(objetoButtonImg);
		}

		//le asociamos cada <ComboBox>
		const comboBoxes = schemasXML[i].getElementsByTagName("ComboBox");
		for (let j = 0; j < comboBoxes.length; j++) {
			const nameComboBox = comboBoxes[j].getAttribute("name");
			const idComboBox = comboBoxes[j].getAttribute("id");
			const positionComboBox = comboBoxes[j].getAttribute("position");
			const sizeComboBox = comboBoxes[j].getAttribute("size");

			const comboBoxConfig = getWidgetConfig("ComboBox", idComboBox);
			if (comboBoxConfig == false) {continue;} //pasamos de este widget, pues no se encontro su id en los widgets permitidos

			const enabled = comboBoxConfig.enabled.toLowerCase() == 'true';
			const onchangesendComboBox = comboBoxConfig.onchangesend.toLowerCase() == 'true';
			const commandComboBox = comboBoxConfig.command;
			const valuesComboBox = comboBoxConfig.values;
			const valuesNamesComboBox = comboBoxConfig.valuesNames;

			const objetoComboBox = new ComboBox(nameComboBox, idComboBox, enabled, positionComboBox, sizeComboBox, onchangesendComboBox, commandComboBox, valuesComboBox, valuesNamesComboBox);
			objetoSchema.asociarComboBox(objetoComboBox);
		}
		//le asociamos cada <Input>
		const inputs = schemasXML[i].getElementsByTagName("Input");
		for (let j = 0; j < inputs.length; j++) {
			const nameInput = inputs[j].getAttribute("name");
			const idInput = inputs[j].getAttribute("id");
			const positionInput = inputs[j].getAttribute("position");
			const sizeInput = inputs[j].getAttribute("size");

			const inputConfig = getWidgetConfig("Input", idInput);
			if (inputConfig == false) {continue;} //pasamos de este widget, pues no se encontro su id en los widgets permitidos

			const enabled = inputConfig.enabled.toLowerCase() == 'true';
			const onchangesendInput = inputConfig.onchangesend.toLowerCase() == 'true';
			const commandInput = inputConfig.command;
			const typeInput = inputConfig.type.toLowerCase();

			const objetoInput = new Input(nameInput, idInput, enabled, positionInput, sizeInput, onchangesendInput, commandInput, typeInput);
			objetoSchema.asociarInput(objetoInput);
		}
		//le asociamos cada <SpinBox>
		const spinBoxes = schemasXML[i].getElementsByTagName("SpinBox");
		for (let j = 0; j < spinBoxes.length; j++) {
			const nameSpinBox = spinBoxes[j].getAttribute("name");
			const idSpinBox = spinBoxes[j].getAttribute("id");
			const positionSpinBox = spinBoxes[j].getAttribute("position");
			const sizeSpinBox = spinBoxes[j].getAttribute("size");

			const spinBoxConfig = getWidgetConfig("SpinBox", idSpinBox);
			if (spinBoxConfig == false) {continue;} //pasamos de este widget, pues no se encontro su id en los widgets permitidos

			const enabled = spinBoxConfig.enabled.toLowerCase() == 'true';
			const onchangesendSpinBox = spinBoxConfig.onchangesend.toLowerCase() == 'true';
			const commandSpinBox = spinBoxConfig.command;
			const rangeSpinBox = spinBoxConfig.range;
			const stepSpinBox = spinBoxConfig.step;
			const initialValueSpinBox = spinBoxConfig.initialValue;

			const objetoSpinBox = new SpinBox(nameSpinBox, idSpinBox, enabled, positionSpinBox, sizeSpinBox, onchangesendSpinBox, commandSpinBox, rangeSpinBox, stepSpinBox, initialValueSpinBox);
			objetoSchema.asociarSpinBox(objetoSpinBox);
		}
		//le asociamos cada <Slider>
		const sliders = schemasXML[i].getElementsByTagName("Slider");
		for (let j = 0; j < sliders.length; j++) {
			const nameSlider = sliders[j].getAttribute("name");
			const idSlider = sliders[j].getAttribute("id");
			const positionSlider = sliders[j].getAttribute("position");
			const sizeSlider = sliders[j].getAttribute("size");
			const orientationSlider = sliders[j].getAttribute("orientation");

			const sliderConfig = getWidgetConfig("Slider", idSlider);
			if (sliderConfig == false) {continue;} //pasamos de este widget, pues no se encontro su id en los widgets permitidos

			const enabled = sliderConfig.enabled.toLowerCase() == 'true';
			const onchangesendSlider = sliderConfig.onchangesend.toLowerCase() == 'true';
			const onreleasesendSlider = sliderConfig.onreleasesend.toLowerCase() == 'true';
			const commandSlider = sliderConfig.command;
			const rangeSlider = sliderConfig.range;
			const stepSlider = sliderConfig.step;
			const initialValueSlider = sliderConfig.initialValue

			const objetoSlider = new Slider(nameSlider, idSlider, enabled, positionSlider, sizeSlider, orientationSlider, onchangesendSlider, onreleasesendSlider, commandSlider, rangeSlider, stepSlider, initialValueSlider);
			objetoSchema.asociarSlider(objetoSlider);
		}
		//le asociamos cada <CheckBox>
		const checkBoxes = schemasXML[i].getElementsByTagName("CheckBox");
		for (let j = 0; j < checkBoxes.length; j++) {
			const nameCheckBox = checkBoxes[j].getAttribute("name");
			const idCheckBox = checkBoxes[j].getAttribute("id");
			const positionCheckBox = checkBoxes[j].getAttribute("position");
			const sizeCheckBox = checkBoxes[j].getAttribute("size");

			const checkBoxConfig = getWidgetConfig("CheckBox", idCheckBox);
			if (checkBoxConfig == false) {continue;} //pasamos de este widget, pues no se encontro su id en los widgets permitidos

			const enabled = checkBoxConfig.enabled.toLowerCase() == 'true';
			const onchangesendCheckBox = checkBoxConfig.onchangesend.toLowerCase() == 'true';
			const commandCheckBox = checkBoxConfig.command;
			const checkedCheckBox = checkBoxConfig.checked.toLowerCase() == 'true';

			const objetoCheckBox = new CheckBox(nameCheckBox, idCheckBox, enabled, positionCheckBox, sizeCheckBox, onchangesendCheckBox, commandCheckBox, checkedCheckBox);
			objetoSchema.asociarCheckBox(objetoCheckBox);
		}
		//le asociamos cada <RadioButtons>
		const radioButtons = schemasXML[i].getElementsByTagName("RadioButtons");
		for (let j = 0; j < radioButtons.length; j++) {
			const nameRadioButtons = radioButtons[j].getAttribute("name");
			const idRadioButtons = radioButtons[j].getAttribute("id");
			const positionRadioButtons = radioButtons[j].getAttribute("position");
			const sizeRadioButtons = radioButtons[j].getAttribute("size");

			const radioButtonsConfig = getWidgetConfig("RadioButtons", idRadioButtons);
			if (radioButtonsConfig == false) {continue;} //pasamos de este widget, pues no se encontro su id en los widgets permitidos

			const enabled = radioButtonsConfig.enabled.toLowerCase() == 'true';
			const onchangesendRadioButtons = radioButtonsConfig.onchangesend.toLowerCase() == 'true';
			const commandRadioButtons = radioButtonsConfig.command;
			const valuesRadioButtons = radioButtonsConfig.values;
			const valuesNamesRadioButtons = radioButtonsConfig.valuesNames;

			const objetoRadioButtons = new RadioButtons(nameRadioButtons, idRadioButtons, enabled, positionRadioButtons, sizeRadioButtons, onchangesendRadioButtons, commandRadioButtons, valuesRadioButtons, valuesNamesRadioButtons);
			objetoSchema.asociarRadioButtons(objetoRadioButtons);
		}
		//le asociamos cada <Joystick>
		const joysticks = schemasXML[i].getElementsByTagName("Joystick");
		for (let j = 0; j < joysticks.length; j++) {
			const nameJoystick = joysticks[j].getAttribute("name");
			const idJoystick = joysticks[j].getAttribute("id");
			const positionJoystick = joysticks[j].getAttribute("position");
			const widthJoystick = joysticks[j].getAttribute("width");

			const joystickConfig = getWidgetConfig("Joystick", idJoystick);
			if (joystickConfig == false) {continue;} //pasamos de este widget, pues no se encontro su id en los widgets permitidos

			const enabled = joystickConfig.enabled.toLowerCase() == 'true';
			const squareJoystick = joystickConfig.square.toLowerCase() == 'true';
			const commandXJoystick = joystickConfig.commandX;
			const commandYJoystick = joystickConfig.commandY;

			const sizeJoystick = [widthJoystick, widthJoystick];

			const objetoJoystick = new Joystick(nameJoystick, idJoystick, enabled, positionJoystick, sizeJoystick, squareJoystick, commandXJoystick, commandYJoystick);
			objetoSchema.asociarJoystick(objetoJoystick);
		}

		//le asociamos cada <Image>
		const images = schemasXML[i].getElementsByTagName("Image");
		for (let j = 0; j < images.length; j++) {
			const idImage = images[j].getAttribute("id");
			const srcImage = images[j].getAttribute("src");
			const objetoImage = new Image(idImage, srcImage);
			objetoSchema.asociarImage(objetoImage);
		}

		objetosSchema.push(objetoSchema);
		objetoSchema.enlazarConDiv();
		window.dispatchEvent(new Event('resize'));
		//objetoSchema.dibujarSchema();
	}
}

function getWidgetConfig(tipoWidget, idWidget)
{
	//preparamos mensaje para desarrollador si no se encuentra el widget
	const widgetNotFound = `El archivo .ric especifica el widget con id "${idWidget}", pero no aparece en el archivo XML de configuración de la aplicación. Consultar widgets permitidos por servidor en <Widgets>, dentro de <DSIremoteInterface>`;
	if (tipoWidget == "Button") {
		for (let i = 0; i < widgets.buttons.length; i++) {
			if (idWidget == widgets.buttons[i].id) {
				return widgets.buttons[i];
			}
		}
		console.error(widgetNotFound)
		return false;
	} else if (tipoWidget == "ButtonImg") {
		for (let i = 0; i < widgets.buttonImgs.length; i++) {
			if (idWidget == widgets.buttonImgs[i].id) {
				return widgets.buttonImgs[i];
			}
		}
		console.error(widgetNotFound)
		return false;
	} else if (tipoWidget == "ComboBox") {
		for (let i = 0; i < widgets.comboBoxs.length; i++) {
			if (idWidget == widgets.comboBoxs[i].id) {
				return widgets.comboBoxs[i];
			}
		}
		console.error(widgetNotFound)
		return false;
	} else if (tipoWidget == "Input") {
		for (let i = 0; i < widgets.inputs.length; i++) {
			if (idWidget == widgets.inputs[i].id) {
				return widgets.inputs[i];
			}
		}
		console.error(widgetNotFound)
		return false;
	} else if (tipoWidget == "SpinBox") {
		for (let i = 0; i < widgets.spinBoxs.length; i++) {
			if (idWidget == widgets.spinBoxs[i].id) {
				return widgets.spinBoxs[i];
			}
		}
		console.error(widgetNotFound)
		return false;
	} else if (tipoWidget == "Slider") {
		for (let i = 0; i < widgets.sliders.length; i++) {
			if (idWidget == widgets.sliders[i].id) {
				return widgets.sliders[i];
			}
		}
		console.error(widgetNotFound)
		return false;
	} else if (tipoWidget == "CheckBox") {
		for (let i = 0; i < widgets.checkBoxs.length; i++) {
			if (idWidget == widgets.checkBoxs[i].id) {
				return widgets.checkBoxs[i];
			}
		}
		console.error(widgetNotFound)
		return false;
	} else if (tipoWidget == "RadioButtons") {
		for (let i = 0; i < widgets.radioButtons.length; i++) {
			if (idWidget == widgets.radioButtons[i].id) {
				return widgets.radioButtons[i];
			}
		}
		console.error(widgetNotFound)
		return false;
	} else if (tipoWidget == "Joystick") {
		for (let i = 0; i < widgets.joysticks.length; i++) {
			if (idWidget == widgets.joysticks[i].id) {
				return widgets.joysticks[i];
			}
		}
		console.error(widgetNotFound)
		return false;
	}
}
