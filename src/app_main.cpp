#include "controllers/free_camera_controller.h"
#include "controllers/chess_camera_controller.h"
#include "spawner.h"
#include "chess_system.h"
#include "king_piece_system.h"
#include "step_system.h"
#include "components.h"
#include "common/enums.h"
#include "network/network.h"

#include <visualray/entry_point.h>

#define VR_ENTRY_POINT
#include <visualray.h>

class Chess final : public vray::Game {
private:
	vray::EngineContext& engine;
	vray::GameContext& game;
	vray::Console* console;
	entt::entity player, board;
	vray::CompCamera* camera;
	Network network;
	FreeCameraController freeCamController;
	ChessCameraController chessCamController;
	Spawner* spawner;
	ChessSystem* chessSystem;
	KingPieceSystem* kingPieceSystem;
	StepSystem* stepSystem;

	void loadAssets();
	void setupCommands();
	void onTargetRemoved(entt::registry& world, entt::entity entity);
	void handleNetwork();
	std::optional<vray::RaycastResult> click(float x, float y, float distance);

public:
	Chess()
		: Game(vray::WindowParams("Chess", 800, 600)),
		engine(getEngineContext()),
		game(getGameContext()) {
		Chess::setFpsLimit(70);
		VR_LOGINFO(VR_VERSION);

		try {
			loadAssets();
		}
		catch (std::exception& exc) {
			VR_ENGINE_LOGERROR(exc.what());
		}

		setupCommands();

		player = game.world.create();

		camera = &game.world.emplace<vray::CompCamera>(player, engine.cameraSystem.createCamera(95.0f, 0.01f, 70.0f));
		camera->setPosition({ 0.0f, 0.63f, -0.46f });

		float pitch = glm::degrees(
			ChessCameraController::calculateCameraPitch(camera->getPosition(), glm::vec3(0.0f))
		);

		VR_LOGIMPORTANT("Pitch calculated: " + STR(pitch));

		camera->setRotation({
			90.0f,
			pitch,
			0.0f
		});

		// camera->setRotation({ 90.0f, -50.16f, 0.0f }); <- this is default

		chessCamController.init(
			{ 0.0f, 0.0f, 0.0f },
			camera->getPosition(),
			camera->getRotation().x,
			camera->getRotation().y
		);

		game.world.emplace<vray::CompSoundListener>(player, vray::CompSoundListener(1.0f));

		freeCamController.setGame(this);
		freeCamController.setLocked(false);
		freeCamController.setMoveSpeed(1.0f);

		engine.cameraSystem.setActiveCamera(camera);

		spawner = new Spawner(game);

		board = spawner->spawnChessBoard({ 0.0f, 0.0f, 0.0f });

		auto& sound = game.world.emplace<vray::CompSound>(board, game.sounds.get("place"));
		//sound.setPosition({ 0.0f, 0.0f, 0.0f });
		//sound.setMaxDistance(1000.0f);
		//sound.setRefDistance(30.0f);

		spawner->spawnLight({ 0.0f, 1.0f, 0.0f }, { 1.0f, 1.0f, 1.0f });

		//BoardEntityGrid grid = spawner->spawnGrid({
		//	0.0f, 
		//	0.06f, 
		//	0.0f
		//}, 0.12f, 8); <- a default one

		auto& boardTransform = game.world.get<vray::CompTransform>(board);
		const glm::vec3 boardSize = boardTransform.getSize();
		float cellHeight = 0.005;

		BoardEntityGrid grid = spawner->spawnGrid(
			{ 0.0f, (boardSize.y / 2.0f) + (cellHeight), 0.0f},
			{ 0.113636363636f, 0.005 },
			8
		);

		chessSystem = new ChessSystem(game, grid);
		spawner->spawnFormation(grid);

		stepSystem = new StepSystem(chessCamController);
		chessCamController.setDuration(stepSystem->getStepDelay());

		BoardEntityGrid& g = chessSystem->getGrid();
		kingPieceSystem = new KingPieceSystem(game, g);

		game.world.on_destroy<CompPieceTarget>().connect<&Chess::onTargetRemoved>(this);
	}

	~Chess() {
		delete kingPieceSystem;
		delete stepSystem;
		delete chessSystem;
		delete spawner;
	}

	void update() override {
		handleNetwork();

		chessSystem->update(deltaTime(), stepSystem);
		stepSystem->update(deltaTime());
		if (!console->isOpened()) freeCamController.update(camera);

		glm::vec3 prevPos = camera->getPosition();

		if (!freeCamController.isLocked()) {
			chessCamController.update(deltaTime(), camera);
		}

		if (chessCamController.isMoving()) {
			glm::vec3 currPos = camera->getPosition();
			//engine.physicsDebugSystem->pushDebugLine(prevPos, currPos);
		}
	}

	void onEvent(vray::Event& evt) override;
};

void Chess::onTargetRemoved(entt::registry& world, entt::entity entity) {
	engine.audio->play(board);
}

void Chess::onEvent(vray::Event& evt) {
	if (!console->isOpened()) freeCamController.rotate(camera, evt);

	vray::EventDispatcher dispatcher(evt);
	dispatcher.fire<vray::MouseClickEvent>([this](vray::MouseClickEvent& evt) -> bool {
		vray::InputService& input = engine.inputService;
		auto result = click(input.getMouseX(), input.getMouseY(), 10.0f);

		if (!result) return false;
		VR_LOGIMPORTANT("Result");

		entt::entity entity = result->hitEntity;
		auto cell = game.world.try_get<CompCell>(entity);
		auto piece = game.world.try_get<CompPiece>(entity);

		entt::entity selectedPiece = chessSystem->getSelectedPiece();
		if (cell) {
			VR_LOGIMPORTANT("Cell coords: " + STR(cell->x) + " " + STR(cell->y));

			if (selectedPiece != entt::null) {
				chessSystem->moveToCell(entity);
				chessSystem->deselect(selectedPiece);
			}
		}
		else if (piece && piece->team == stepSystem->getCurrentTeam()) {
			chessSystem->select(entity);
			std::string pieceType = pieceTypeToString(piece->type);
			std::string pieceTeam = pieceTeamToString(piece->team);
			VR_LOGIMPORTANT("Piece: " + pieceTeam + " " + pieceType);
		}

		return true;
	});

	dispatcher.fire<vray::KeyPressedEvent>([this](vray::KeyPressedEvent evt) -> bool {
		if (evt.getKeyCode() != VR_KEY_GRAVE_ACCENT) return false;
		vray::Console* console = engine.debugger->getConsole();
		console->setOpened(!console->isOpened());
		return true;
	});
}

std::optional<vray::RaycastResult> Chess::click(float mouseX, float mouseY, float distance) {
	glm::vec3 start(0.0f);
	glm::vec3 direction(0.0f);

	if (!freeCamController.isLocked()) {
		float x = (2.0f * mouseX) / getWindow()->getWidth() - 1.0f;
		float y = 1.0f - (2.0f * mouseY) / (getWindow()->getHeight());

		glm::mat4 inverseView = glm::inverse(
			engine.cameraSystem.getProjectionMatrix() * engine.cameraSystem.getViewMatrix()
		);

		glm::vec4 ndcNear(x, y, -1.0f, 1.0f);
		glm::vec4 ndcFar(x, y, 1.0f, 1.0f);

		glm::vec4 worldNear = inverseView * ndcNear;
		worldNear /= worldNear.w;
		glm::vec4 worldFar = inverseView * ndcFar;
		worldFar /= worldFar.w;

		start = glm::vec3(worldNear);
		direction = glm::normalize(glm::vec3(worldFar) - start);
	}
	else {
		start = camera->getPosition();
		camera->calculateFront(direction);
	}

	glm::vec3 end = start + direction * distance;

	//engine.physicsDebugSystem->pushDebugLine(start, end);
	return engine.physics->raycastFront(start, end);
}

void Chess::setupCommands() {
	console = engine.debugger->getConsole();

	console->addCommand("pos", [this](const std::vector<std::string>& args) {
		console->write("Position: " + glm::to_string(camera->getPosition()));
		console->write("Rotation: " + glm::to_string(camera->getRotation()));
	});

	console->addCommand("aabbs", [this](const std::vector<std::string>& args) {
		if (args.size() <= 1) {
			console->write("No such args!");
			return;
		}

		bool enabled = (args[1] == "1") ? true : false;
		if (!engine.physicsDebugSystem) {
			console->write("Phsysics debug system is missing!");
			return;
		}
		engine.physicsDebugSystem->setEnabled(enabled);
	});

	console->addCommand("freec", [this](const std::vector<std::string>& args) {
		if (args.size() <= 1) {
			console->write("No such args!");
			return;
		}

		bool locked = (args[1] == "1") ? true : false;
		freeCamController.setLocked(locked);
	});

	//console->execute("aabbs 1");
}

void Chess::handleNetwork() {
	network.poll();

	network.getMessageBuffer()->each([this](const NetworkMessage& message) {

	});
}

void Chess::loadAssets() {
	game.meshes.load("models/bishop.obj", "bishop");
	game.meshes.load("models/king.obj", "king");
	game.meshes.load("models/knight.obj", "knight");
	game.meshes.load("models/pawn.obj", "pawn");
	game.meshes.load("models/queen.obj", "queen");
	game.meshes.load("models/rook.obj", "rook");
	game.meshes.load("models/chess_board.obj", "chess_board");
	game.meshes.load("models/cube.obj", "cube");
	game.textures.load("textures/generic.png", "generic");
	game.textures.load("textures/chess_board.png", "chess_board");
	game.sounds.load("sounds/place.ogg", "place");
}

VR_IMPLEMENT_GAME(Chess);