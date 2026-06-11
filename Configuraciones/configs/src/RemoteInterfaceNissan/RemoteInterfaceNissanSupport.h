#pragma once

#define DATETIME_FORMAT "yyyy-MM-dd hh:mm:ss"

#define RED "rgb(244,67,54)"
#define GREEN "rgb(76,175,80)"
#define ORANGE "rgb(255,152,0)"
#define BLUE "rgb(60,60,255)"
#define GREY "rgb(178,178,178)"

constexpr char operario[] = "operario";
constexpr char admin[] = "admin";

constexpr char error_apertura_bbdd[] = "No se puede abrir la bbdd.";

// Señales
constexpr char rowcolor[] = "rowcolor";
// Operario
	constexpr char part_id[] = "part_id";
	constexpr char part_numero[] = "part_numero";
	constexpr char part_datetime[] = "part_datetime";
	constexpr char part_referencia[] = "part_referencia";
	constexpr char part_repetido[] = "part_repetido";
	constexpr char part_resultado[] = "part_resultado";
	constexpr char part_abortado[] = "part_abortado";

	constexpr char defecto_numero[] = "defecto_numero";
	constexpr char defecto_diametro[] = "defecto_diametro";
	constexpr char defecto_zona[] = "defecto_zona";
	constexpr char defecto_profundidad[] = "defecto_profundidad";
	constexpr char defecto_resultado[] = "defecto_resultado";
	constexpr char defecto_tipo[] = "defecto_tipo";

	constexpr char defecto_numero_patron[] = "defecto_numero_patron";
	constexpr char defecto_diametro_patron[] = "defecto_diametro_patron";
	constexpr char defecto_zona_patron[] = "defecto_zona_patron";
	constexpr char defecto_profundidad_patron[] = "defecto_profundidad_patron";
	constexpr char defecto_resultado_patron[] = "defecto_resultado_patron";
	constexpr char defecto_tipo_patron[] = "defecto_tipo_patron";
	constexpr char defecto_marcado_patron[] = "defecto_marcado_patron";
	constexpr char defecto_patron_id_patron[] = "defecto_patron_id_patron";

	constexpr char medida_numero[] = "medida_numero";  // En principio no se usa
	constexpr char medida_nombre[] = "medida_nombre";
	constexpr char medida_nominal[] = "medida_nominal";
	constexpr char medida_resultado[] = "medida_resultado";
	constexpr char medida_tol_inferior[] = "medida_tol_inferior";
	constexpr char medida_tol_superior[] = "medida_tol_superior";
	constexpr char medida_valor[] = "medida_valor";
// Admin
	constexpr char lote_id[] = "lote_id";
	constexpr char lote_nombre[] = "lote_nombre";
	constexpr char lote_fecha_inicio[] = "lote_fecha_inicio";
	constexpr char lote_fecha_fin[] = "lote_fecha_fin";

	constexpr char part_id_hist[] = "part_id_hist";
	constexpr char part_numero_hist[] = "part_numero_hist";
	constexpr char part_datetime_hist[] = "part_datetime_hist";
	constexpr char part_referencia_hist[] = "part_referencia_hist";
	constexpr char part_repetido_hist[] = "part_repetido_hist";
	constexpr char part_resultado_hist[] = "part_resultado_hist";
	constexpr char part_abortado_hist[] = "part_abortado_hist";

	constexpr char part_patron_id_hist[] = "part_patron_id_hist";
	constexpr char part_patron_datetime_hist[] = "part_patron_datetime_hist";
	constexpr char part_patron_description_hist[] = "part_patron_description_hist";

	constexpr char defecto_numero_hist[] = "defecto_numero_hist";
	constexpr char defecto_diametro_hist[] = "defecto_diametro_hist";
	constexpr char defecto_zona_hist[] = "defecto_zona_hist";
	constexpr char defecto_profundidad_hist[] = "defecto_profundidad_hist";
	constexpr char defecto_resultado_hist[] = "defecto_resultado_hist";
	constexpr char defecto_tipo_hist[] = "defecto_tipo_hist";

	constexpr char defecto_numero_patron_hist[] = "defecto_numero_patron_hist";
	constexpr char defecto_diametro_patron_hist[] = "defecto_diametro_patron_hist";
	constexpr char defecto_zona_patron_hist[] = "defecto_zona_patron_hist";
	constexpr char defecto_profundidad_patron_hist[] = "defecto_profundidad_patron_hist";
	constexpr char defecto_resultado_patron_hist[] = "defecto_resultado_patron_hist";
	constexpr char defecto_tipo_patron_hist[] = "defecto_tipo_patron_hist";
	constexpr char defecto_marcado_patron_hist[] = "defecto_marcado_patron_hist";
	constexpr char defecto_patron_id_patron_hist[] = "defecto_patron_id_patron_hist";

	constexpr char medida_numero_hist[] = "medida_numero_hist";  // En principio no se usa
	constexpr char medida_nombre_hist[] = "medida_nombre_hist";
	constexpr char medida_nominal_hist[] = "medida_nominal_hist";
	constexpr char medida_resultado_hist[] = "medida_resultado_hist";
	constexpr char medida_tol_inferior_hist[] = "medida_tol_inferior_hist";
	constexpr char medida_tol_superior_hist[] = "medida_tol_superior_hist";
	constexpr char medida_valor_hist[] = "medida_valor_hist";
// Ids de schemas
constexpr char schemaproduccion[] = "schemaproduccion";
constexpr char schema1[] = "schema1";
constexpr char schema2[] = "schema2";
constexpr char schema3[] = "schema3";
constexpr char schemapatron[] = "schemapatron";

constexpr char schema1hist[] = "schema1hist";
constexpr char schema2hist[] = "schema2hist";
constexpr char schema3hist[] = "schema3hist";
constexpr char schemapatronhist[] = "schemapatronhist";

// Títulos Schema
constexpr char titulo_schemaproduccion[] = "Discos desde %1";
constexpr char titulo_schema1[] = "Defectos Disco #%1 (Pista Sup)";
constexpr char titulo_schema2[] = "Defectos Disco #%1 (Pista Inf)";
constexpr char titulo_schema3[] = "Medidas Disco #%1";
constexpr char titulo_schemapatron[] = "Defectos Disco Patrón %1";

// Ids de Tablas
// operario
	constexpr char tabladiscos[] = "tabladiscos";
	constexpr char tabladefectos[] = "tabladefectos";
	constexpr char tablamedidas[] = "tablamedidas";
	constexpr char tabladefectospatron[] = "tabladefectospatron";

// admin
	constexpr char tabladiscoshist[] = "tabladiscoshist";
	constexpr char tabladiscospatronhist[] = "tabladiscospatronhist";
	constexpr char tablaloteshist[] = "tablaloteshist";
	constexpr char tabladefectoshist[] = "tabladefectoshist";
	constexpr char tablamedidashist[] = "tablamedidashist";
	constexpr char tabladefectospatronhist[] = "tabladefectospatronhist";

// Títulos Tabla
constexpr char titulo_tabladiscos[] = "Discos, Lote: %1";
constexpr char titulo_tabladiscospatron[] = "Discos Patrón";
constexpr char titulo_tablalotes[] = "Lotes";
constexpr char titulo_tabladefectos[] = "Defectos Disco #%1";
constexpr char titulo_tabladefectospatron[] = "Defectos Disco Patrón";
constexpr char titulo_tablamedidas[] = "Medidas Disco #%1";

// Imágenes de los schema
constexpr char img0_DiametroExterno[] = "img0_DiametroExterno";
constexpr char img1_DiametroExterno[] = "img1_DiametroExterno";
constexpr char img0_PistaSuperior[] = "img0_PistaSuperior";
constexpr char img0_Judder[] = "img0_Judder";
constexpr char img0_ExteriorSombrero[] = "img0_ExteriorSombrero";
constexpr char img0_CaraAmarreRueda[] = "img0_CaraAmarreRueda";
constexpr char img0_DiametroEncaste[] = "img0_DiametroEncaste";
constexpr char img1_DiametroEncaste[] = "img1_DiametroEncaste";
constexpr char img1_PistaInferior[] = "img1_PistaInferior";
constexpr char img1_DiametroInteriorSombrero[] = "img1_DiametroInteriorSombrero";
constexpr char img1_DiametroInteriorPista[] = "img1_DiametroInteriorPista";
constexpr char img1_Bruto[] = "img1_Bruto";
constexpr char img1_CaraAmarreCubo[] = "img1_CaraAmarreCubo";

constexpr char defecto_patron[] = "defecto_patron_%1";
constexpr char resultado_patron_ok[] = "resultado_patron_ok";
constexpr char resultado_patron_nok[] = "resultado_patron_nok";

// Variables de producción
constexpr char current_lot_id[] = "current_lot_id";
constexpr char previous_lot_id[] = "previous_lot_id";
constexpr char current_hist_lot_id[] = "current_hist_lot_id";
constexpr char last_reset_operario_counter[] = "last_reset_operario_counter";

// Comandos de control
constexpr char comandoDisco[] = "comandoDisco";
constexpr char comandoLoteHist[] = "comandoLoteHist";
constexpr char comandoDiscoHist[] = "comandoDiscoHist";
constexpr char comandoLote[] = "comandoLote";
constexpr char comandoDiscoPatronHist[] = "comandoDiscoPatronHist";
constexpr char comandoContinuarLoteAnterior[] = "comandoContinuarLoteAnterior";
constexpr char comandoActualizarZonasEscaneo[] = "comandoActualizarZonasEscaneo";
constexpr char comandoDescartarCambios[] = "comandoDescartarCambios";
constexpr char comandoMatarCore[] = "comandoMatarCore";
constexpr char tabladiscos_informe[] = "tabladiscos_informe";
constexpr char tabladiscoshist_informe[] = "tabladiscoshist_informe";

// Nombres de zonas
constexpr char diametro_externo[] = "diámetro externo";
constexpr char pista_superior[] = "pista superior";
constexpr char judder[] = "judder";
constexpr char exterior_sombrero[] = "exterior sombrero";
constexpr char cara_amarre_rueda[] = "cara amarre rueda";
constexpr char diametro_encaste[] = "diámetro encaste";
constexpr char pista_inferior[] = "pista inferior";
constexpr char diametro_interior_sombrero[] = "diámetro interior sombrero";
constexpr char diametro_interior_pista[] = "diámetro interior pista";
constexpr char bruto[] = "bruto";
constexpr char cara_amarre_cubo[] = "cara amarre cubo";

// Checkbox de zonas
constexpr char checkBoxDiametroExterno[] = "checkBoxDiametroExterno";
constexpr char checkBoxPistaSuperior[] = "checkBoxPistaSuperior";
constexpr char checkBoxJudder[] = "checkBoxJudder";
constexpr char checkBoxExteriorSombrero[] = "checkBoxExteriorSombrero";
constexpr char checkBoxCaraAmarreRueda[] = "checkBoxCaraAmarreRueda";
constexpr char checkBoxDiametroEncaste[] = "checkBoxDiametroEncaste";
constexpr char checkBoxPistaInferior[] = "checkBoxPistaInferior";
constexpr char checkBoxDiametroInteriorSombrero[] = "checkBoxDiametroInteriorSombrero";
constexpr char checkBoxDiametroInteriorPista[] = "checkBoxDiametroInteriorPista";
constexpr char checkBoxBruto[] = "checkBoxBruto";
constexpr char checkBoxCaraAmarreCubo[] = "checkBoxCaraAmarreCubo";

// Comandos de zonas (enabled)
constexpr char enabledDiametroExterno[] = "enabledDiametroExterno";
constexpr char enabledPistaSuperior[] = "enabledPistaSuperior";
constexpr char enabledJudder[] = "enabledJudder";
constexpr char enabledExteriorSombrero[] = "enabledExteriorSombrero";
constexpr char enabledCaraAmarreRueda[] = "enabledCaraAmarreRueda";
constexpr char enabledDiametroEncaste[] = "enabledDiametroEncaste";
constexpr char enabledPistaInferior[] = "enabledPistaInferior";
constexpr char enabledDiametroInteriorSombrero[] = "enabledDiametroInteriorSombrero";
constexpr char enabledDiametroInteriorPista[] = "enabledDiametroInteriorPista";
constexpr char enabledBruto[] = "enabledBruto";
constexpr char enabledCaraAmarreCubo[] = "enabledCaraAmarreCubo";

// Inputs de zonas (diameter)
constexpr char inputDiametroExterno_diameter[] = "inputDiametroExterno_diameter";
constexpr char inputPistaSuperior_diameter[] = "inputPistaSuperior_diameter";
constexpr char inputJudder_diameter[] = "inputJudder_diameter";
constexpr char inputExteriorSombrero_diameter[] = "inputExteriorSombrero_diameter";
constexpr char inputCaraAmarreRueda_diameter[] = "inputCaraAmarreRueda_diameter";
constexpr char inputDiametroEncaste_diameter[] = "inputDiametroEncaste_diameter";
constexpr char inputPistaInferior_diameter[] = "inputPistaInferior_diameter";
constexpr char inputDiametroInteriorSombrero_diameter[] = "inputDiametroInteriorSombrero_diameter";
constexpr char inputDiametroInteriorPista_diameter[] = "inputDiametroInteriorPista_diameter";
constexpr char inputBruto_diameter[] = "inputBruto_diameter";
constexpr char inputCaraAmarreCubo_diameter[] = "inputCaraAmarreCubo_diameter";

// Comandos de zonas (diameter)
constexpr char diameterDiametroExterno[] = "diameterDiametroExterno";
constexpr char diameterPistaSuperior[] = "diameterPistaSuperior";
constexpr char diameterJudder[] = "diameterJudder";
constexpr char diameterExteriorSombrero[] = "diameterExteriorSombrero";
constexpr char diameterCaraAmarreRueda[] = "diameterCaraAmarreRueda";
constexpr char diameterDiametroEncaste[] = "diameterDiametroEncaste";
constexpr char diameterPistaInferior[] = "diameterPistaInferior";
constexpr char diameterDiametroInteriorSombrero[] = "diameterDiametroInteriorSombrero";
constexpr char diameterDiametroInteriorPista[] = "diameterDiametroInteriorPista";
constexpr char diameterBruto[] = "diameterBruto";
constexpr char diameterCaraAmarreCubo[] = "diameterCaraAmarreCubo";

// Inputs de zonas (depth)
constexpr char inputDiametroExterno_depth[] = "inputDiametroExterno_depth";
constexpr char inputPistaSuperior_depth[] = "inputPistaSuperior_depth";
constexpr char inputJudder_depth[] = "inputJudder_depth";
constexpr char inputExteriorSombrero_depth[] = "inputExteriorSombrero_depth";
constexpr char inputCaraAmarreRueda_depth[] = "inputCaraAmarreRueda_depth";
constexpr char inputDiametroEncaste_depth[] = "inputDiametroEncaste_depth";
constexpr char inputPistaInferior_depth[] = "inputPistaInferior_depth";
constexpr char inputDiametroInteriorSombrero_depth[] = "inputDiametroInteriorSombrero_depth";
constexpr char inputDiametroInteriorPista_depth[] = "inputDiametroInteriorPista_depth";
constexpr char inputBruto_depth[] = "inputBruto_depth";
constexpr char inputCaraAmarreCubo_depth[] = "inputCaraAmarreCubo_depth";

// Comandos de zonas (depth)
constexpr char depthDiametroExterno[] = "depthDiametroExterno";
constexpr char depthPistaSuperior[] = "depthPistaSuperior";
constexpr char depthJudder[] = "depthJudder";
constexpr char depthExteriorSombrero[] = "depthExteriorSombrero";
constexpr char depthCaraAmarreRueda[] = "depthCaraAmarreRueda";
constexpr char depthDiametroEncaste[] = "depthDiametroEncaste";
constexpr char depthPistaInferior[] = "depthPistaInferior";
constexpr char depthDiametroInteriorSombrero[] = "depthDiametroInteriorSombrero";
constexpr char depthDiametroInteriorPista[] = "depthDiametroInteriorPista";
constexpr char depthBruto[] = "depthBruto";
constexpr char depthCaraAmarreCubo[] = "depthCaraAmarreCubo";

// Inputs varios
constexpr char inputLote[] = "inputLote";
constexpr char input_discos_ok[] = "input_discos_ok";
constexpr char input_discos_nok[] = "input_discos_nok";
constexpr char input_discos_inspeccionados[] = "input_discos_inspeccionados";
constexpr char input_discos_abortados[] = "input_discos_abortados";


// Logs para operario y para admin
constexpr char status[] = "status";
constexpr char warning[] = "warning";
constexpr char error[] = "error";
constexpr char log_status_operario[] = "log_status_operario";
constexpr char log_warning_operario[] = "log_warning_operario";
constexpr char log_error_operario[] = "log_error_operario";
constexpr char log_status_admin[] = "log_status_admin";
constexpr char log_warning_admin[] = "log_warning_admin";
constexpr char log_error_admin[] = "log_error_admin";
