/*
 * Copyright 2015-2018 ARM Limited
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "spirv_cpp.hpp"

using namespace spv;
using namespace spirv_cross;
using namespace std;

void CompilerCPP::emit_buffer_block(const SPIRVariable &var)
{
	add_resource_name(var.self);

	auto &type = get<SPIRType>(var.basetype);
	auto instance_name = to_name(var.self);

	uint32_t descriptor_set = meta[var.self].decoration.set;
	uint32_t binding = meta[var.self].decoration.binding;

	max_binding_count = ( max_binding_count < binding ) ? binding : max_binding_count;
	max_set_count = ( max_set_count < descriptor_set ) ? descriptor_set : max_set_count;

	emit_block_struct(type);
	emit_block_struct_to_header(var, type);
	auto buffer_name = to_name(var.self);	
}

void CompilerCPP::emit_interface_block(const SPIRVariable &var)
{
	add_resource_name(var.self);

	auto &type = get<SPIRType>(var.basetype);

	const char *qual = var.storage == StorageClassInput ? "StageInput" : "StageOutput";
	const char *lowerqual = var.storage == StorageClassInput ? "stage_input" : "stage_output";
	auto instance_name = to_name(var.self);
	uint32_t location = meta[var.self].decoration.location;

	string buffer_name;
	auto flags = meta[type.self].decoration.decoration_flags;
	if (flags.get(DecorationBlock))
	{
		emit_block_struct(type);
		buffer_name = to_name(type.self);
	}
	else
	{
		buffer_name = type_to_glsl(type);
		if(buffer_name.substr(0, 6) == std::string("struct"))
		{
			buffer_name = buffer_name.substr(7, buffer_name.size() - 7); //TODO correct implementation
			buffer_name = std::string("Shader::") + buffer_name;
		}
	}

	uint32_t descriptor_set = meta[var.self].decoration.set;
	uint32_t binding = meta[var.self].decoration.binding;

	// if(var.storage == StorageClassInput)
	// {
	// 	mInputs.push_back({ buffer_name, instance_name, " ", descriptor_set, binding });
	// }
	// else
	// {
	// 	mOutputs.push_back({ buffer_name, instance_name, " ", descriptor_set, binding });
	// }

	// statement("internal::", qual, "<", buffer_name, type_to_array_glsl(type), "> ", instance_name, "__;");
	// statement_no_indent("#define ", instance_name, " __res->", instance_name, "__.get()");
	// resource_registrations.push_back(join("s.register_", lowerqual, "(", instance_name, "__", ", ", location, ");"));
	// statement("");
}

void CompilerCPP::emit_shared(const SPIRVariable &var)
{
	add_resource_name(var.self);

	auto instance_name = to_name(var.self);
	statement(CompilerGLSL::variable_decl(var), ";");
	statement_no_indent("#define ", instance_name, " __res->", instance_name);
}

void CompilerCPP::emit_uniform(const SPIRVariable &var)
{
	add_resource_name(var.self);

	auto &type = get<SPIRType>(var.basetype);
	auto instance_name = to_name(var.self);

	uint32_t descriptor_set = meta[var.self].decoration.set;
	uint32_t binding = meta[var.self].decoration.binding;
	uint32_t location = meta[var.self].decoration.location;

	string type_name = type_to_glsl(type);
	remap_variable_type_name(type, instance_name, type_name);

	if (type.basetype == SPIRType::Image || type.basetype == SPIRType::SampledImage ||
	    type.basetype == SPIRType::AtomicCounter)
	{
		statement("internal::Resource<", type_name, type_to_array_glsl(type), "> ", instance_name, "__;");
		statement_no_indent("#define ", instance_name, " __res->", instance_name, "__.get()");
		resource_registrations.push_back(
		    join("s.register_resource(", instance_name, "__", ", ", descriptor_set, ", ", binding, ");"));
	}
	else
	{
		statement("internal::UniformConstant<", type_name, type_to_array_glsl(type), "> ", instance_name, "__;");
		statement_no_indent("#define ", instance_name, " __res->", instance_name, "__.get()");
		resource_registrations.push_back(
		    join("s.register_uniform_constant(", instance_name, "__", ", ", location, ");"));
	}

	statement("");
}

void CompilerCPP::emit_push_constant_block(const SPIRVariable &var)
{
	add_resource_name(var.self);

	auto &type = get<SPIRType>(var.basetype);
	auto &flags = meta[var.self].decoration.decoration_flags;
	if (flags.get(DecorationBinding) || flags.get(DecorationDescriptorSet))
		SPIRV_CROSS_THROW("Push constant blocks cannot be compiled to GLSL with Binding or Set syntax. "
		                  "Remap to location with reflection API first or disable these decorations.");

	emit_block_struct(type);
	auto buffer_name = to_name(type.self);
	auto instance_name = to_name(var.self);

	statement("internal::PushConstant<", buffer_name, type_to_array_glsl(type), "> ", instance_name, ";");
	statement_no_indent("#define ", instance_name, " __res->", instance_name, ".get()");
	resource_registrations.push_back(join("s.register_push_constant(", instance_name, "__", ");"));
	statement("");
}

void CompilerCPP::emit_block_struct_to_header(const SPIRVariable& var, SPIRType& type)
{
	auto &self = get<SPIRType>(type.self);
	self.type_alias = 0;

	mContainers.emplace_back(storage_io_info());
	emit_struct_to_header(self, mContainers[mContainers.size()-1].buffer, var);
}
void CompilerCPP::emit_block_struct(SPIRType &type)
{
	// C++ can't do interface blocks, so we fake it by emitting a separate struct.
	// However, these structs are not allowed to alias anything, so remove it before
	// emitting the struct.
	//
	// The type we have here needs to be resolved to the non-pointer type so we can remove aliases.
	auto &self = get<SPIRType>(type.self);
	self.type_alias = 0;
	//emit_struct(self);
}

void CompilerCPP::get_buffer_flags() 
{
	const auto& res = get_shader_resources();
	const auto& storage_buffers = res.storage_buffers;
	for(const auto& buffer : storage_buffers)
	{				
			const SPIRVariable* buffer_variable = maybe_get<SPIRVariable>(buffer.id);
		 	const Bitset buffer_flags = get_buffer_block_flags(*buffer_variable);

			auto instance_name = to_name(buffer.id);

			auto &type = get<SPIRType>(buffer.base_type_id);
			auto buffer_name = type_to_glsl(type);

			if(buffer_name.substr(0, 6) == std::string("struct"))
			{
				buffer_name = buffer_name.substr(7, buffer_name.size() - 7); //TODO correct implementation
				buffer_name = std::string("Shader::") + buffer_name;
			}

			auto buffer_type = get_buffer_type(type);

			uint32_t descriptor_set = meta[buffer.id].decoration.set;
			uint32_t binding = meta[buffer.id].decoration.binding;

		 	if(buffer_flags.get(spv::DecorationNonWritable))
		 	{							    
		 		mInputs.push_back({ buffer_name, instance_name, buffer_type, descriptor_set, binding });
		 	}
		 	else
		 	{
		 		mOutputs.push_back({ buffer_name, instance_name, buffer_type, descriptor_set, binding });
		 	}
	}

	for(const auto& input : res.stage_inputs)
	{
		const SPIRVariable* input_variable = maybe_get<SPIRVariable>(input.id);
		auto instance_name = to_name(input.id);

		auto &type = get<SPIRType>(input.type_id);
		auto input_type = get_buffer_type(type);
		auto glsl_type_name = type_to_glsl(type);

		uint32_t location = meta[input.id].decoration.location;

		mStageInputs.push_back({ glsl_type_name, instance_name, input_type, location });
	}

	for(const auto& output : res.stage_outputs)
	{
		const SPIRVariable* output_variable = maybe_get<SPIRVariable>(output.id);
		auto instance_name = to_name(output.id);

		auto &type = get<SPIRType>(output.type_id);
		auto output_type = get_buffer_type(type);
		auto glsl_type_name = type_to_glsl(type);

		uint32_t location = meta[output.id].decoration.location;

		mStageInputs.push_back({ glsl_type_name, instance_name, output_type, location });
	}
}

void CompilerCPP::emit_functions_override()
{
    statement("");
    statement("public:");

    statement("void Execute() override");
    begin_scope();
        statement("//TODO");
    end_scope();
    statement("");

    //overriding GetInput
    statement("ArrakisFrameGraphResource* GetInput() const override");
    begin_scope();

	if (!mInputs.empty())
		statement("return m", mInputs[0].buffer, ";");

    end_scope();

    statement("");
    //Overriding GetOutput
    statement("ArrakisFrameGraphResource* GetOutput() const override");
    begin_scope();

	if (!mOutputs.empty())
		statement("return m", mOutputs[0].buffer, ";");

    end_scope();
    
}

void CompilerCPP::emit_stage_io()
{
	for (const auto& vInput: mInputs)
		statement("ArrakisBuffer* m", vInput.buffer, ";" );

	for (const auto& vOutput : mOutputs)
		statement("ArrakisBuffer* m", vOutput.buffer, ";");

	for (const auto& vInput: mStageInputs)
		statement("ArrakisBuffer* m", vInput.buffer, ";" );

	for (const auto& vOutput : mStageOutputs)
		statement("ArrakisBuffer* m", vOutput.buffer, ";");
}

void CompilerCPP::emit_constructor()
{
	std::string class_name;
	//manipulate 
	if (output_file.size() > 2)
		class_name = output_file.substr(0, output_file.size() - 2);

	statement("explicit " + class_name + "()");
	//statement(" : ArrakisShaderTransformed(aShaderStage),");
	statement(" : ArrakisShaderTransformed(" + shader_type_arrakis + " ," + std::to_string(max_set_count) + "), ");

	for(unsigned int i = 0; i < mInputs.size(); ++i)
	{
		const auto& vInput = mInputs[i];	
		if( ( i == mInputs.size() - 1 ) && mOutputs.empty())
		{
			statement("m", vInput.buffer, "(gDynamicRHI->RHICreateBuffer(", vInput.buffer_type,
			          ",", vInput.descriptor_index,",", vInput.binding_index, ",new ArrakisBufferBlockContainer<", vInput.name, ">()" ,")),");
		}	
		else
		{
			statement("m", vInput.buffer, "(gDynamicRHI->RHICreateBuffer(", vInput.buffer_type,
			          ",", vInput.descriptor_index,",", vInput.binding_index, ",new ArrakisBufferBlockContainer<", vInput.name, ">()" ,")),");
		}
	}

	for(unsigned int i = 0; i < mStageInputs.size(); ++i)
	{
		const auto& vInput = mStageInputs[i];	
		if( ( i == mInputs.size() - 1 ) && mOutputs.empty())
		{
			statement("m", vInput.buffer, "(gDynamicRHI->RHICreateUniformBuffer(", vInput.buffer_type,
			          ",", vInput.location, ",new ArrakisBufferBlockContainer<", vInput.name, ">()" ,")),");
		}	
		else
		{
			statement("m", vInput.buffer, "(gDynamicRHI->RHICreateUniformBuffer(", vInput.buffer_type,
			          ",", vInput.location, ",new ArrakisBufferBlockContainer<", vInput.name, ">()" ,")),");
		}
	}

	for (unsigned int i = 0; i < mOutputs.size(); ++i)
	{
		const auto& vOutput = mOutputs[i];
		if (i == mOutputs.size() - 1)
		{
			statement("m", vOutput.buffer, "(gDynamicRHI->RHICreateBuffer(", vOutput.buffer_type,
			          ",", vOutput.descriptor_index,",", vOutput.binding_index, ",new ArrakisBufferBlockContainer<", vOutput.name, ">()" ,")),");
		}
		else
		{
			statement("m", vOutput.buffer, "(gDynamicRHI->RHICreateBuffer(", vOutput.buffer_type,
			          ",", vOutput.descriptor_index,",", vOutput.binding_index, ",new ArrakisBufferBlockContainer<", vOutput.name, ">()" ,")),");
		}
	}

	for(unsigned int i = 0; i < mStageOutputs.size(); ++i)
	{
		const auto& vOutput = mStageOutputs[i];	
		if( i == mInputs.size() - 1 )
		{
			statement("m", vOutput.buffer, "(gDynamicRHI->RHICreateUniformBuffer(", vOutput.buffer_type,
			          ",", vOutput.location, ",new ArrakisBufferBlockContainer<", vOutput.name, ">()" ,")),");
		}	
		else
		{
			statement("m", vOutput.buffer, "(gDynamicRHI->RHICreateUniformBuffer(", vOutput.buffer_type,
			          ",", vOutput.location, ",new ArrakisBufferBlockContainer<", vOutput.name, ">()" ,")),");
		}
	}

	begin_scope();

	unsigned int vInputSize = (mInputs.size() > 0) ? mInputs.size() - 1  : 0;
	unsigned int vOutputSize = (mOutputs.size() > 0) ? mOutputs.size() - 1 : 0;

	for (unsigned int i = 0; i < vInputSize; i++)
	{
		const auto& vInputCurr = mInputs[i];		
		const auto& vInputNext = mInputs[i + 1];
		statement("m", vInputCurr.buffer, "->mNext = m", vInputNext.buffer, ";");
	}

	for (unsigned int i = 0; i < vOutputSize; i++)
	{
		const auto& vOutputCurr = mOutputs[i];
		const auto& vOutputNext = mOutputs[i + 1];
		statement("m", vOutputCurr.buffer, "->mNext = m", vOutputNext.buffer, ";");
	}
	end_scope();
	statement("");
}

void CompilerCPP::check_emit_includes()
{
	bool emitted = false;
	for (auto &id : ids)
	{
		if (id.get_type() == TypeType)
		{
			auto &type = id.get<SPIRType>();
			if (type.basetype == SPIRType::Struct && type.array.empty() && !type.pointer &&
			    (!meta[type.self].decoration.decoration_flags.get(DecorationBlock) &&
			     !meta[type.self].decoration.decoration_flags.get(DecorationBufferBlock)))
			{
				if (!emitted)
				{
					mHeaders.push_back("#include \"ArrakisBuffer.h\" ");
					emitted = true;
					break;
				}
			}
		}
	}

	// Output UBOs and SSBOs
	for (auto &id : ids)
	{
		if (id.get_type() == TypeVariable)
		{
			auto &var = id.get<SPIRVariable>();
			auto &type = get<SPIRType>(var.basetype);

			if (var.storage != StorageClassFunction && type.pointer && type.storage == StorageClassUniform &&
			    !is_hidden_variable(var) &&
			    (meta[type.self].decoration.decoration_flags.get(DecorationBlock) ||
			     meta[type.self].decoration.decoration_flags.get(DecorationBufferBlock)))
			{
				if (!emitted)
				{
					mHeaders.push_back("#include \"ArrakisBuffer.h\" ");
					emitted = true;
					break;
				}
			}
		}
	}

	// Output push constant blocks
	for (auto &id : ids)
	{
		if (id.get_type() == TypeVariable)
		{
			auto &var = id.get<SPIRVariable>();
			auto &type = get<SPIRType>(var.basetype);
			if (!is_hidden_variable(var) && var.storage != StorageClassFunction && type.pointer &&
			    type.storage == StorageClassPushConstant)
			{
				if (!emitted)
				{
					mHeaders.push_back("#include \"ArrakisBuffer.h\" ");
					emitted = true;
					break;
				}
			}
		}
	}

	// Output in/out interfaces.
	for (auto &id : ids)
	{
		if (id.get_type() == TypeVariable)
		{
			auto &var = id.get<SPIRVariable>();
			auto &type = get<SPIRType>(var.basetype);

			if (var.storage != StorageClassFunction && !is_hidden_variable(var) && type.pointer &&
			    (var.storage == StorageClassInput || var.storage == StorageClassOutput) &&
			    interface_variable_exists_in_entry_point(var.self))
			{
				if (!emitted)
				{
					mHeaders.push_back("#include \"ArrakisBuffer.h\" ");
					emitted = true;
					break;
				}
			}
		}
	}

	// Output Uniform Constants (values, samplers, images, etc).
	for (auto &id : ids)
	{
		if (id.get_type() == TypeVariable)
		{
			auto &var = id.get<SPIRVariable>();
			auto &type = get<SPIRType>(var.basetype);

			if (var.storage != StorageClassFunction && !is_hidden_variable(var) && type.pointer &&
			    (type.storage == StorageClassUniformConstant || type.storage == StorageClassAtomicCounter))
			{
				if (!emitted)
				{
					mHeaders.push_back("#include \"ArrakisBuffer.h\" ");
					emitted = true;
					break;
				}
			}
		}
	}

	for (const auto& vHeader : mHeaders)
		statement(vHeader,"\n");
}

void CompilerCPP::emit_resources()
{
	// Output all basic struct types which are not Block or BufferBlock as these are declared inplace
	// when such variables are instantiated.
	for (auto &id : ids)
	{
		if (id.get_type() == TypeType)
		{
			auto &type = id.get<SPIRType>();
			if (type.basetype == SPIRType::Struct && type.array.empty() && !type.pointer &&
			    (!meta[type.self].decoration.decoration_flags.get(DecorationBlock) &&
			     !meta[type.self].decoration.decoration_flags.get(DecorationBufferBlock)))
			{
				//emit_struct(type);
			}
		}
	}

	// statement("struct Resources : ", resource_type);
	// begin_scope();

	// Output UBOs and SSBOs
	for (auto &id : ids)
	{
		if (id.get_type() == TypeVariable)
		{
			auto &var = id.get<SPIRVariable>();
			auto &type = get<SPIRType>(var.basetype);

			if (var.storage != StorageClassFunction && type.pointer && type.storage == StorageClassUniform &&
			    !is_hidden_variable(var) &&
			    (meta[type.self].decoration.decoration_flags.get(DecorationBlock) ||
			     meta[type.self].decoration.decoration_flags.get(DecorationBufferBlock)))
			{
				emit_buffer_block(var);
			}
		}
	}

	// Output push constant blocks
	for (auto &id : ids)
	{
		if (id.get_type() == TypeVariable)
		{
			auto &var = id.get<SPIRVariable>();
			auto &type = get<SPIRType>(var.basetype);
			if (!is_hidden_variable(var) && var.storage != StorageClassFunction && type.pointer &&
			    type.storage == StorageClassPushConstant)
			{
				//emit_push_constant_block(var);
			}
		}
	}

	// Output in/out interfaces.
	for (auto &id : ids)
	{
		if (id.get_type() == TypeVariable)
		{
			auto &var = id.get<SPIRVariable>();
			auto &type = get<SPIRType>(var.basetype);

			if (var.storage != StorageClassFunction && !is_hidden_variable(var) && type.pointer &&
			    (var.storage == StorageClassInput || var.storage == StorageClassOutput) &&
			    interface_variable_exists_in_entry_point(var.self))
			{
				//emit_interface_block(var);
			}
		}
	}

	// Output Uniform Constants (values, samplers, images, etc).
	for (auto &id : ids)
	{
		if (id.get_type() == TypeVariable)
		{
			auto &var = id.get<SPIRVariable>();
			auto &type = get<SPIRType>(var.basetype);

			if (var.storage != StorageClassFunction && !is_hidden_variable(var) && type.pointer &&
			    (type.storage == StorageClassUniformConstant || type.storage == StorageClassAtomicCounter))
			{
				//emit_uniform(var);
			}
		}
	}

	// Global variables.
	bool emitted = false;
	for (auto global : global_variables)
	{
		auto &var = get<SPIRVariable>(global);
		if (var.storage == StorageClassWorkgroup)
		{
			//emit_shared(var);
			emitted = true;
		}
	}

	if (emitted)
		statement("");

	// declare_undefined_values();

	// statement("inline void init(spirv_cross_shader& s)");
	// begin_scope();
	// statement(resource_type, "::init(s);");
	// for (auto &reg : resource_registrations)
	// 	statement(reg);
	// end_scope();
	// resource_registrations.clear();

	// end_scope_decl();

	// statement("");
	// statement("Resources* __res;");
	// if (get_entry_point().model == ExecutionModelGLCompute)
	// 	statement("ComputePrivateResources __priv_res;");
	// statement("");

	// Emit regular globals which are allocated per invocation.
	emitted = false;
	for (auto global : global_variables)
	{
		auto &var = get<SPIRVariable>(global);
		if (var.storage == StorageClassPrivate)
		{
			if (var.storage == StorageClassWorkgroup)
				emit_shared(var);
			else
				statement(CompilerGLSL::variable_decl(var), ";");
			emitted = true;
		}
	}

	if (emitted)
		statement("");
}

string CompilerCPP::compile()
{
	// Force a classic "C" locale, reverts when function returns
	ClassicLocale classic_locale;

	// Do not deal with ES-isms like precision, older extensions and such.
	options.es = false;
	options.version = 450;
	backend.float_literal_suffix = true;
	backend.double_literal_suffix = false;
	backend.long_long_literal_suffix = true;
	backend.uint32_t_literal_suffix = true;
	backend.basic_int_type = "int32_t";
	backend.basic_uint_type = "uint32_t";
	backend.swizzle_is_function = true;
	backend.shared_is_implied = true;
	backend.flexible_member_array_supported = false;
	backend.explicit_struct_type = true;
	backend.use_initializer_list = true;

	build_function_control_flow_graphs_and_analyze();
	update_active_builtins();

	uint32_t pass_count = 0;
	do
	{
		if (pass_count >= 3)
			SPIRV_CROSS_THROW("Over 3 compilation loops detected. Must be a bug!");

		resource_registrations.clear();
		reset();

		// Move constructor for this type is broken on GCC 4.9 ...
		buffer = unique_ptr<ostringstream>(new ostringstream());

		emit_header();
		emit_resources();
		emit_header_file();
		//emit_function(get<SPIRFunction>(entry_point), Bitset());

		pass_count++;
	} while (force_recompile);

	emit_constructor();
	emit_stage_io();
	emit_functions_override();
	// Match opening scope of emit_header().
	end_scope_decl();
	// namespace
	//end_scope();

	// Emit C entry points
	//emit_c_linkage();

	// Entry point in CPP is always main() for the time being.
	get_entry_point().name = "main";

	return buffer->str();
}

void CompilerCPP::emit_c_linkage()
{
	statement("");

	statement("spirv_cross_shader_t *spirv_cross_construct(void)");
	begin_scope();
	statement("return new ", impl_type, "();");
	end_scope();

	statement("");
	statement("void spirv_cross_destruct(spirv_cross_shader_t *shader)");
	begin_scope();
	statement("delete static_cast<", impl_type, "*>(shader);");
	end_scope();

	statement("");
	statement("void spirv_cross_invoke(spirv_cross_shader_t *shader)");
	begin_scope();
	statement("static_cast<", impl_type, "*>(shader)->invoke();");
	end_scope();

	statement("");
	statement("static const struct spirv_cross_interface vtable =");
	begin_scope();
	statement("spirv_cross_construct,");
	statement("spirv_cross_destruct,");
	statement("spirv_cross_invoke,");
	end_scope_decl();

	statement("");
	statement("const struct spirv_cross_interface *",
	          interface_name.empty() ? string("spirv_cross_get_interface") : interface_name, "(void)");
	begin_scope();
	statement("return &vtable;");
	end_scope();
}

void CompilerCPP::emit_function_prototype(SPIRFunction &func, const Bitset &)
{
	if (func.self != entry_point)
		add_function_overload(func);

	local_variable_names = resource_names;
	string decl;

	auto &type = get<SPIRType>(func.return_type);
	decl += "inline ";
	decl += type_to_glsl(type);
	decl += " ";

	if (func.self == entry_point)
	{
		decl += "main";
		processing_entry_point = true;
	}
	else
		decl += to_name(func.self);

	decl += "(";
	for (auto &arg : func.arguments)
	{
		add_local_variable_name(arg.id);

		decl += argument_decl(arg);
		if (&arg != &func.arguments.back())
			decl += ", ";

		// Hold a pointer to the parameter so we can invalidate the readonly field if needed.
		auto *var = maybe_get<SPIRVariable>(arg.id);
		if (var)
			var->parameter = &arg;
	}

	decl += ")";
	statement(decl);
}

string CompilerCPP::argument_decl(const SPIRFunction::Parameter &arg)
{
	auto &type = expression_type(arg.id);
	bool constref = !type.pointer || arg.write_count == 0;

	auto &var = get<SPIRVariable>(arg.id);

	string base = type_to_glsl(type);
	string variable_name = to_name(var.self);
	remap_variable_type_name(type, variable_name, base);

	for (uint32_t i = 0; i < type.array.size(); i++)
		base = join("std::array<", base, ", ", to_array_size(type, i), ">");

	return join(constref ? "const " : "", base, " &", variable_name);
}

string CompilerCPP::variable_decl(const SPIRType &type, const string &name, uint32_t /* id */)
{
	string base = type_to_glsl(type);
	remap_variable_type_name(type, name, base);
	bool runtime = false;

	for (uint32_t i = 0; i < type.array.size(); i++)
	{
		auto &array = type.array[i];
		if (!array && type.array_size_literal[i])
		{
			// Avoid using runtime arrays with std::array since this is undefined.
			// Runtime arrays cannot be passed around as values, so this is fine.
			runtime = true;
		}
		else
			base = join("std::array<", base, ", ", to_array_size(type, i), ">");
	}
	base += ' ';
	return base + name + (runtime ? "[1]" : "");
}

void CompilerCPP::emit_header()
{
	auto &execution = get_entry_point();

	statement("// This C++ shader is autogenerated by spirv-cross and ZENO.");
    statement("#pragma once"); //hope it works everywhere
	statement("#include \"spirv_cross/internal_interface.hpp\"");
	statement("#include \"spirv_cross/external_interface.h\"");
	// Needed to properly implement GLSL-style arrays.
	statement("#include <array>");
	statement("#include <stdint.h>");
    statement("#include \"ArrakisShaderTransformed.h\" ");

	mHeaderName = output_file.substr(0, output_file.size()-2);
	mHeaderName += "Resources.h"; //what an ugly solution
	statement( "#include \"" + mHeaderName + "\" ");

	check_emit_includes();

	statement("");	

    std::string class_name;
    //manipulate 
    if(output_file.size() > 2)
        class_name = output_file.substr(0, output_file.size() - 2);

    statement("using namespace spirv_cross;");
    statement("using namespace glm;");
    statement("");

	statement("class " + class_name + " : public ArrakisShaderTransformed");
	begin_scope();    
    statement("");

    statement("public:");
	switch (execution.model){
	case ExecutionModelGeometry:
		 shader_type_arrakis = "ArrakisShaderStage::GEOMETRY";
	case ExecutionModelTessellationControl:
		 shader_type_arrakis = "ArrakisShaderStage::TESSELATION_CONTROL";
	case ExecutionModelTessellationEvaluation:
		 shader_type_arrakis = "ArrakisShaderStage::TESSELATION_EVALUATION";
	case ExecutionModelGLCompute:
		 shader_type_arrakis = "ArrakisShaderStage::COMPUTE";
	case ExecutionModelFragment:
		 shader_type_arrakis = "ArrakisShaderStage::FRAGMENT";
	case ExecutionModelVertex:
		//statement("struct Shader");
		//begin_scope();
		 shader_type_arrakis = "ArrakisShaderStage::VERTEX";
		break;

	default:
		SPIRV_CROSS_THROW("Unsupported execution model.");
	}

	switch (execution.model)
	{
	case ExecutionModelGeometry:
		impl_type = "GeometryShader<Impl::Shader, Impl::Shader::Resources>";
		resource_type = "GeometryResources";
		break;

	case ExecutionModelVertex:
		impl_type = "VertexShader<Impl::Shader, Impl::Shader::Resources>";
		resource_type = "VertexResources";
		break;

	case ExecutionModelFragment:
		impl_type = "FragmentShader<Impl::Shader, Impl::Shader::Resources>";
		resource_type = "FragmentResources";
		break;

	case ExecutionModelGLCompute:
		impl_type = join("ComputeShader<Impl::Shader, Impl::Shader::Resources, ", execution.workgroup_size.x, ", ",
		                 execution.workgroup_size.y, ", ", execution.workgroup_size.z, ">");
		resource_type = "ComputeResources";
		break;

	case ExecutionModelTessellationControl:
		impl_type = "TessControlShader<Impl::Shader, Impl::Shader::Resources>";
		resource_type = "TessControlResources";
		break;

	case ExecutionModelTessellationEvaluation:
		impl_type = "TessEvaluationShader<Impl::Shader, Impl::Shader::Resources>";
		resource_type = "TessEvaluationResources";
		break;

	default:
		SPIRV_CROSS_THROW("Unsupported execution model.");
	}
}
void CompilerCPP::emit_header_file()
{
	mTypeHeader = std::ofstream(mHeaderName);
	for(const auto& types : mContainers)
		 mTypeHeader << types.buffer;

	mTypeHeader.close();
}

std::string CompilerCPP::get_buffer_type(const SPIRType &type)
{
	if( type.storage == StorageClass::StorageClassGeneric )
		return "ArrakisBufferType::STORAGE";

	if( type.storage == StorageClass::StorageClassUniform )
		return "ArrakisBufferType::UNIFORM";

	if( type.storage == StorageClass::StorageClassInput )
		return "ArrakisBufferType::UNIFORM";

	if( type.storage == StorageClass::StorageClassOutput )
		return "ArrakisBufferType::UNIFORM";

}

//create absolute path member