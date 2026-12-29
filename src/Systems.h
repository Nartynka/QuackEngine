#pragma once

#include <memory>

namespace Quack
{
	class Scene;
	class Shader;

	void RenderShapes(const std::shared_ptr<Scene> scene, Shader& shader);

	void RenderModels(const std::shared_ptr<Scene> scene, Shader& shader);

	void RenderCollisionShapes(const std::shared_ptr<Scene> scene);

	// Physics
	void StepPhysics(const std::shared_ptr<Scene> scene, float dt);

	void UpdateTransform(const std::shared_ptr<Scene> scene);
}
