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
		bool changed = false;
		changed |= ImGui::DragFloat3("Translation: ", (float*)&translation);
		changed |= ImGui::DragFloat3("Scale: ", (float*)&scale);

		auto eulers = LocalEuler();
		ImGui::Text("Rotation: "); ImGui::SameLine(); ImGui::PushItemWidth(50.f);
		bool rotated = false;
		rotated |= ImGui::SliderAngle("X:", &eulers.x); ImGui::SameLine();
		rotated |= ImGui::SliderAngle("Y:", &eulers.y); ImGui::SameLine();
		rotated |= ImGui::SliderAngle("Z:", &eulers.z);
		ImGui::PopItemWidth();

		if (rotated) SetEulerAngles(eulers);

		Behaviour<Transform> newParent;
		std::string selected = parent ? DFS_SCENE->GetName(parent().entity) : "None";
		if (Defenestrate::GUI::BehaviourSource("Parent: ", selected, newParent)) { SetParentKeep(newParent); };

		changed |= rotated;
		if (changed) SetDirty();
	}

public:

	matrix Matrix() const
	{
		MakeMatrix();
		if (parent)
		{
			return parent().Matrix() * transform;
		}
		return transform;
	}

	matrix LocalMatrix() const
	{
		MakeMatrix();
		return transform;
	}

	// world getters
	float3 Translation() const { return float3(Matrix()[3]); }

	float3 Scale() const
	{
		matrix m = Matrix();
		return float3(glm::length(float3(m[0])), glm::length(float3(m[1])), glm::length(float3(m[2])));
	}

	glm::quat Rotation() const
	{
		matrix m = Matrix();
		float3 s = Scale();
		glm::mat3 r(float3(m[0]) / s.x, float3(m[1]) / s.y, float3(m[2]) / s.z);
		return glm::normalize(glm::quat_cast(r));
	}

	// local getters and setters
	const float3& LocalTranslationConst() const { return translation; }
	const float3& LocalScaleConst() const { return scale; }
	const glm::quat& LocalRotationConst() const { return rotation; }
	float3& LocalTranslation() { SetDirty(); return translation; }
	float3& LocalScale() { SetDirty(); return scale; }
	glm::quat& LocalRotation() { SetDirty(); return rotation; }

	float3 Forward() const { return Rotation() * float3(0.f, 0.f, 1.f); };
	float3 Right() const { return Rotation() * float3(1.f, 0.f, 0.f); };
	float3 Up() const { return Rotation() * float3(0.f, 1.f, 0.f); };

	// world setters
	void SetWorldTranslation(const float3& t) { SetDirty(); auto t4 = parent ? glm::inverse(parent().Matrix()) * float4(t, 1.f) : t; translation = float3(t4.x, t4.y, t4.z); };

	void Translate(const float3& delta) { SetDirty(); translation += delta; }

	void Rotate(const glm::quat& deltaRot) { SetDirty(); rotation *= deltaRot; }
	void Rotate(const float3& eulerDeltas) { Rotate(glm::quat(eulerDeltas)); }

	float LocalEulerX() const { return glm::eulerAngles(rotation).x; }
	float LocalEulerY() const { return glm::eulerAngles(rotation).y; }
	float LocalEulerZ() const { return glm::eulerAngles(rotation).z; }
	float3 LocalEuler()  const { return glm::eulerAngles(rotation); }

	void SetEulerX(float x) { SetEulerAngles(x, LocalEulerY(), LocalEulerZ()); }
	void SetEulerY(float y) { SetEulerAngles(LocalEulerX(), y, LocalEulerZ()); }
	void SetEulerZ(float z) { SetEulerAngles(LocalEulerX(), LocalEulerY(), z); }

	void SetEulerAngles(float x, float y, float z) { SetDirty(); rotation = glm::quat(float3(x, y, z)); }
	void SetEulerAngles(float3 angles) { SetEulerAngles(angles.x, angles.y, angles.z); }

	void SetParentKeep(Behaviour<Transform> p) 
	{
		EnsureParentNotSelf();
		// consolidate previous transform
		if (parent)
		{
			float3 skew; float4 persp;
			glm::decompose(Matrix(), scale, rotation, translation, skew, persp);
		}

		parent = p;
		EnsureParentNotSelf();

		// maintain previous transform
		if (parent)
		{
			float3 skew; float4 persp;
			glm::decompose(glm::inverse(parent().Matrix()) * LocalMatrix(), scale, rotation, translation, skew, persp);
		}

		SetDirty(); 
	}
	void SetParent(Behaviour<Transform> p)
	{
		parent = p;
		EnsureParentNotSelf();
		SetDirty();
	}
	Behaviour<Transform> GetParent() { return parent; }

	void EnsureParentNotSelf() const
	{
		if (parent.owner == entity.id)
		{
			DFS_ERROR("An entity was parented to itself, something went wrong! This has been reversed.");
			parent.bucket = nullptr;
			parent.owner = 1010101010;
			parent.n = 444444444444444444;
		}
	}
private:
	void MakeMatrix() const
	{
		if (dirty)
		{
			dirty = false;
			transform = glm::translate(translation) * glm::toMat4(rotation) * glm::scale(scale);
		}
	}

	void SetDirty() const
	{
		dirty = true;
		OnDirtied();
	}
private:
	mutable Behaviour<Transform> parent;

	float3 translation = { 0.f,0.f,0.f };
	float3 scale = { 1.f,1.f,1.f };
	glm::quat rotation;

	mutable matrix transform;
	mutable bool dirty = false;
public:	
	mutable Defenestrate::Event<> OnDirtied;
public: // serialiation
	std::vector<std::byte> Serialize() override
	{
		std::vector<std::byte> data;
		Defenestrate::SceneSerializer::Insert(&translation, sizeof(translation), data);
		Defenestrate::SceneSerializer::Insert(&scale, sizeof(scale), data);
		Defenestrate::SceneSerializer::Insert(&rotation, sizeof(rotation), data);
		bool hasParent = false; 
		if (parent){ hasParent = true; }
		Defenestrate::SceneSerializer::Insert(&hasParent, sizeof(hasParent), data);
		Defenestrate::SceneSerializer::Insert(&parent.owner, sizeof(parent.owner), data);
		Defenestrate::SceneSerializer::Insert(&parent.n, sizeof(parent.n), data);
		return data;
	}

	void DeSerialize(std::vector<std::byte>&& blob) override
	{
		std::istringstream data(std::string(reinterpret_cast<const char*>(blob.data()), blob.size()));
		Defenestrate::SceneSerializer::ReadFrom(&translation, sizeof(translation), data);
		Defenestrate::SceneSerializer::ReadFrom(&scale, sizeof(scale), data);
		Defenestrate::SceneSerializer::ReadFrom(&rotation, sizeof(rotation), data);
		bool hasParent = false;
		Defenestrate::SceneSerializer::ReadFrom(&hasParent, sizeof(hasParent), data);
		if (hasParent)
		{
			Behaviour<Transform> _parent = {};
			Defenestrate::SceneSerializer::ReadFrom(&_parent.owner, sizeof(_parent.owner), data);
			Defenestrate::SceneSerializer::ReadFrom(&_parent.n, sizeof(_parent.n), data);
			DFS_SCENE->FillHandle(_parent);
			SetParent(_parent);
		}
		else {
			parent.bucket = nullptr;
			parent.owner = 1010101010;
			parent.n = 444444444444444444;
		}

		dirty = true;
	}

};