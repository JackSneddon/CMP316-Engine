#pragma once
#include <Defenestrate/Defenestrate.h>

class Transform : public Defenestrate::BehaviorBase
{
public:
	Transform()
	{
		MakeMatrix();
		SetEulerAngles(0.f, 0.f, 0.f);
	}
	DEFAULT_COPY_MOVE(Transform);
	virtual ~Transform() = default;

	Transform operator*(Transform& other) {
		Transform T = {};
		auto m = Matrix() * other.Matrix();
		T = m;
		return T;
	}

	auto operator= (const glm::mat4x4& mat) -> Transform& {
		glm::vec3 skew;
		glm::vec4 perspective;
		glm::decompose(mat, scale, rotation, translation, skew, perspective);
		return *this;
	}

public:
	/*
	* this is where scene-called functions would go
	* transform has none though, except editor
	*/

	virtual void OnDrawEditor() override
	{
		ImGui::DragFloat3("Translation: ", (float*)&translation);
		ImGui::DragFloat3("Scale: ", (float*)&scale);

		auto eulers = AsEuler();
		ImGui::Text("Rotation: "); ImGui::SameLine(); ImGui::PushItemWidth(50.f);
		ImGui::SliderAngle("X:", &eulers.x); ImGui::SameLine();
		ImGui::SliderAngle("Y:", &eulers.y); ImGui::SameLine();
		ImGui::SliderAngle("Z:", &eulers.z);
		ImGui::PopItemWidth();
		SetEulerAngles(eulers);

		int o = parent? parent.owner : -1;
		ImGui::InputInt("Parent: ", &o);
		if(parent) parent.owner =o;
	}

public:

	matrix Matrix()
	{
		MakeMatrix();
		if (parent) return parent().Matrix() * transform;
		return transform;
	}

	// getters and setters
	float3& Translation() { dirty = true; return translation; }
	const float3& Translation() const { return translation; }
	float3& Scale() { dirty = true; return scale; }
	const float3& Scale() const { return scale; }
	glm::quat& Rotation() { dirty = true; return rotation; }
	const glm::quat& Rotation() const {return rotation; }

	void Rotate(const glm::quat& deltaRot) { dirty = true; rotation *= deltaRot; };
	void Rotate(const float3& eulerDeltas){dirty = true; Rotate(glm::quat(eulerDeltas));};

	float AsEulerX() const { return glm::eulerAngles(rotation).x; }
	float AsEulerY() const { return glm::eulerAngles(rotation).y; }
	float AsEulerZ() const { return glm::eulerAngles(rotation).z; }

	float3 AsEuler() const { return glm::eulerAngles(rotation); }

	void SetEulerX(float x) { SetEulerAngles(x, AsEulerY(), AsEulerZ()); }
	void SetEulerY(float y) { SetEulerAngles(AsEulerX(), y, AsEulerZ()); }
	void SetEulerZ(float z) { SetEulerAngles(AsEulerX(), AsEulerY(), z); }

	void SetEulerAngles(float x, float y, float z) { dirty = true; rotation = glm::toQuat(glm::yawPitchRoll(y, x, z)); }
	void SetEulerAngles(float3 angles) { SetEulerAngles(angles.x,angles.y, angles.z); }

	void SetParent(Behaviour<Transform> p) { parent = p; }
	Behaviour<Transform> GetParent() { return parent; }
private:
	void MakeMatrix()
	{
		if (dirty)
		{
			dirty = false;
			transform = glm::translate(translation) * glm::toMat4(rotation) * glm::scale(scale);
		}
	}
private:
	Behaviour<Transform> parent;
	float3 translation = {0.f,0.f,0.f};
	float3 scale = {1.f,1.f,1.f};
	glm::quat rotation;
	matrix transform;

	bool dirty = false;
};